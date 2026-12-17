#include "AnmInstruction.hpp"
#include "AnmScriptMath.hpp"
#include "AnmRenderContext.hpp"
#include "CollisionGeometry.hpp"
#include "AnmManager.hpp"
#include "AnmEffects.hpp"
#include "Gui.hpp"
#include "GameThread.hpp"
#include "PosVel.hpp"
#include "Rng.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace th18 {

typedef int (__fastcall *SpriteSelector)(AnmVm*, int);
extern SpriteSelector g_AnmSpriteSelectors[]; // 0x004B48C0
typedef int (__fastcall *AnmTickCallback)(AnmVm*);
extern AnmTickCallback g_AnmTickCallbacks[]; // 0x004B4254
extern AnmTickCallback g_AnmPostTickCallbacks[]; // 0x0050764C
extern Vec3 g_AnmInheritedPositionDelta; // 0x004CD5B4

namespace {

struct Operands {
    AnmVm& vm;
    AnmInstruction& ins;

    int Raw(int index) const { return ins.arguments[index].integer; }

    int Int(int index) const
    {
        int value = Raw(index);
        return (ins.variableMask & (1u << index)) ? vm.ReadIntOperand(value) : value;
    }

    __forceinline int ChildScript(int& slot) const
    {
        int script = Raw(0);
        if (ins.variableMask & 1) {
            script = vm.ReadIntOperand(script);
            slot = vm.anmSlot;
        }
        return script;
    }

    float Float(int index) const
    {
        float value = ins.arguments[index].real;
        return (ins.variableMask & (1u << index)) ? vm.ReadFloatOperand(value) : value;
    }

    int& IntRef()
    {
        return *vm.ResolveIntOperand(&ins.arguments[0].integer, ins.variableMask, 0);
    }

    float& FloatRef(int index = 0)
    {
        return *vm.ResolveFloatOperand(&ins.arguments[index].real, ins.variableMask, index);
    }

    Vec2 Pair(int first) const
    {
        unsigned short mask = ins.variableMask;
        float y = ins.arguments[first + 1].real;
        if (mask & (1u << (first + 1))) {
            y = vm.ReadFloatOperand(y);
            mask = ins.variableMask;
        }
        float x = ins.arguments[first].real;
        if (mask & (1u << first)) x = vm.ReadFloatOperand(x);
        Vec2 pair;
        pair.InitializeComponents(x, y);
        return pair;
    }

    Vec3 Triple(int first) const
    {
        Vec3 value;
        value.z = Float(first + 2);
        value.y = Float(first + 1);
        value.x = Float(first);
        return value;
    }

    Vec3 Position() const
    {
        unsigned short mask = ins.variableMask;
        float z = ins.arguments[2].real;
        if (mask & 4) {
            z = vm.ReadFloatOperand(z);
            mask = ins.variableMask;
        }
        float y = ins.arguments[1].real;
        if (mask & 2) {
            y = vm.ReadFloatOperand(y);
            mask = ins.variableMask;
        }
        float x = ins.arguments[0].real;
        if (mask & 1) x = vm.ReadFloatOperand(x);
        return {x, y, z};
    }

    void Jump(int first) const
    {
        vm.scriptTime.SetFrame(Raw(first + 1));
        vm.instructionOffset = Raw(first);
    }
};

void SetBits(unsigned int& flags, unsigned int mask, unsigned int value)
{
    flags = (flags & ~mask) | (value & mask);
}

__forceinline void BeginScrollInterpolation(const Operands& args, FloatInterpolator& interpolation,
                                            const float& initial)
{
    unsigned short mask = args.ins.variableMask;
    float goal = args.ins.arguments[2].real;
    if (mask & 4) {
        goal = args.vm.ReadFloatOperand(goal);
        mask = args.ins.variableMask;
    }
    int duration = args.Raw(0);
    const float zero = 0.0f;
    if (mask & 1) duration = args.vm.ReadIntOperand(duration);
    interpolation.SetDuration(duration);
    interpolation.SetTangentStart(zero);
    interpolation.SetTangentEnd(zero);
    interpolation.SetMode(args.Raw(1));
    interpolation.SetInitial(initial);
    interpolation.SetGoal(goal);
    interpolation.Reset();
}

__forceinline void BeginVectorInterpolation(Vec3Interpolator& interpolation, int duration, int mode,
                              const Vec3& initial, const Vec3& goal,
                              const Vec3& startTangent, const Vec3& endTangent)
{
    interpolation.SetDuration(duration);
    interpolation.SetTangentStart(startTangent);
    interpolation.SetTangentEnd(endTangent);
    interpolation.SetMode(mode);
    interpolation.SetInitial(initial);
    interpolation.SetGoal(goal);
    interpolation.Reset();
}

// Both the immediate UV opcode and the per-frame path normalize
// the four native Vec3 corners individually.
__forceinline void UpdateQuadUvs(AnmVm& vm)
{
    Vec3 corners[4];
    vm.GetQuadCorners(corners);
    NormalizeTexturePoint(&vm.spriteUvs[0], &corners[0]);
    NormalizeTexturePoint(&vm.spriteUvs[1], &corners[1]);
    NormalizeTexturePoint(&vm.spriteUvs[2], &corners[2]);
    NormalizeTexturePoint(&vm.spriteUvs[3], &corners[3]);
}

} // namespace

int AnmVm::RunScript()
{
    AnmVm& vm = *this;
    AnmInstruction* current;
    const Vec3 zero3 = {0.0f, 0.0f, 0.0f};
    const float savedSpeed = g_AnmGameSpeed;
    if (vm.renderFlagsRaw & 0x800) {
        g_AnmGameSpeed = 1.0f;
    }
    AnmVm* transformParent = vm.transformParent;
    float slowdown = transformParent && !vm.renderFlags.ignoreParentScale
        ? transformParent->GetTimeSlowdown() : vm.timeSlowdown;
    if (slowdown > 0.0f) {
        transformParent = vm.transformParent;
        slowdown = transformParent && !vm.renderFlags.ignoreParentScale
            ? transformParent->GetTimeSlowdown() : vm.timeSlowdown;
        const float adjustedSpeed = savedSpeed - slowdown * savedSpeed;
        g_AnmGameSpeed = adjustedSpeed;
        if (adjustedSpeed < 0.0f) {
            g_AnmGameSpeed = 0.0f;
        }
    }

    const int tickCallback = vm.tickCallback;
    if (tickCallback != 0 && g_AnmTickCallbacks[tickCallback](&vm)) {
        goto removeVm;
    }
    if (vm.instructionOffset < 0 || (vm.anchorFlagsRaw & 0x200000)) {
        goto endFrame;
    }
    vm.elapsedTime.Tick();

    if (vm.interrupt == 0) {
        if ((vm.renderFlagsRaw & 0x30000) == 0x10000 &&
            g_GameThread && (g_GameThread->anmFreezeFlags & 2)) {
            goto endFrame;
        }
        goto dispatchScript;
    }
    {
        AnmInstruction* stream = g_AnmManager->loaded[vm.anmSlot]->scripts[vm.scriptIndex];
        current = reinterpret_cast<AnmInstruction*>(
            reinterpret_cast<char*>(stream) + vm.instructionOffset);
    }

findInterrupt: {
        // Both the entry interrupt and the interrupt-wait opcode use
        // the same native label scanner, with -1 as the fallback label.
        AnmInstruction* marker = vm.GetLoadedFile()->GetScript(vm.scriptIndex);
        AnmInstruction* fallback = NULL;
        int restartOffset = 0;
        int fallbackOffset = 0;
        for (;;) {
            const short opcode = marker->opcode;
            if (opcode == 5) {
                const int label = marker->arguments[0].integer;
                if (label == vm.interrupt) {
                    break;
                }
                if (label == -1) {
                    fallback = marker;
                    fallbackOffset = restartOffset;
                }
            } else if (opcode == -1) {
                break;
            }
            restartOffset += marker->length;
            marker = marker->Next();
        }
        vm.anchorFlagsRaw &= ~0x4000u;
        vm.interrupt = 0;
        if (marker->opcode != 5) {
            marker = fallback;
            restartOffset = fallbackOffset;
        }
        if (marker) {
            vm.interruptReturnTime = vm.scriptTime;
            vm.interruptReturnOffset = vm.instructionOffset;
            restartOffset += marker->length;
            vm.scriptTime.SetFrame(marker->time);
            vm.anchorFlags.visible = 1;
            vm.instructionOffset = restartOffset;
        } else if (current->opcode == 3) {
            vm.scriptTime--;
            goto updateFrame;
        }
    }

dispatchScript:
    for (;;) {
        int slot = vm.anmSlot;
        AnmInstruction* stream = g_AnmManager->loaded[slot]->scripts[vm.scriptIndex];
        current = reinterpret_cast<AnmInstruction*>(
            reinterpret_cast<char*>(stream) + vm.instructionOffset);
        AnmInstruction& ins = *current;
        if (ins.time > vm.scriptTime.current) {
            break;
        }
        Operands a = {vm, ins};
        switch (ins.opcode) {
        case -1:
        case 1:
            vm.anchorFlags.visible = 0;
            vm.instructionOffset = -1;
            goto removeVm;
        case 2:
            vm.instructionOffset = -1;
            goto endFrame;

        // Direct and counted branches.
        case 200:
            a.Jump(0);
            continue;
        case 201:
            --a.IntRef();
            if (a.Int(0) > 0) { a.Jump(1); continue; }
            break;
        case 6: {
            vm.scriptTime.AdvanceFraction((float)-a.Int(0));
            break;
        }
        case 4:
            vm.anchorFlags.visible = 0;
            // fall through: invisible interrupt wait
        case 3:
            if (vm.interrupt != 0) {
                goto findInterrupt;
            }
            vm.anchorFlagsRaw |= 0x4000;
            vm.scriptTime--;
            goto updateFrame;
        case 5:
            break; // interrupt label
        case 7:
            vm.scriptTime = vm.interruptReturnTime;
            vm.instructionOffset = vm.interruptReturnOffset;
            continue;

        // Assignment.
        case 100: {
            unsigned short mask = ins.variableMask;
            int value = a.Raw(1);
            if (mask & 2) {
                value = vm.ReadIntOperand(value);
                mask = ins.variableMask;
            }
            *vm.ResolveIntOperand(&ins.arguments[0].integer, mask, 0) = value;
            break;
        }
        case 101: {
            unsigned short mask = ins.variableMask;
            float value = ins.arguments[1].real;
            if (mask & 2) {
                value = vm.ReadFloatOperand(value);
                mask = ins.variableMask;
            }
            *vm.ResolveFloatOperand(&ins.arguments[0].real, mask, 0) = value;
            break;
        }

        // Three-operand arithmetic, retaining the target's operand read order.
        case 112: { int lhs = a.Int(1), rhs = a.Int(2); a.IntRef() = lhs + rhs; break; }
        case 113: { float lhs = a.Float(1), rhs = a.Float(2); a.FloatRef() = lhs + rhs; break; }
        case 114: { int lhs = a.Int(1), rhs = a.Int(2); a.IntRef() = lhs - rhs; break; }
        case 115: { float lhs = a.Float(1), rhs = a.Float(2); a.FloatRef() = lhs - rhs; break; }
        case 116: { int lhs = a.Int(1), rhs = a.Int(2); a.IntRef() = lhs * rhs; break; }
        case 117: { float lhs = a.Float(1), rhs = a.Float(2); a.FloatRef() = lhs * rhs; break; }
        case 118: { int lhs = a.Int(1), rhs = a.Int(2); a.IntRef() = lhs / rhs; break; }
        case 119: { float lhs = a.Float(1), rhs = a.Float(2); a.FloatRef() = lhs / rhs; break; }
        case 120: { int lhs = a.Int(1), rhs = a.Int(2); a.IntRef() = lhs % rhs; break; }
        case 121: {
            float rhs = a.Float(2), lhs = a.Float(1);
            float& destination = a.FloatRef();
            destination = ScriptRemainder(lhs, rhs);
            break;
        }

        // In-place arithmetic.
        case 102: { int value = a.Int(1); a.IntRef() += value; break; }
        case 103: { float value = a.Float(1); a.FloatRef() += value; break; }
        case 104: { int value = a.Int(1); a.IntRef() -= value; break; }
        case 105: { float value = a.Float(1); a.FloatRef() -= value; break; }
        case 106: { int value = a.Int(1); a.IntRef() *= value; break; }
        case 107: { float value = a.Float(1); a.FloatRef() *= value; break; }
        case 108: { int value = a.Int(1); a.IntRef() /= value; break; }
        case 109: { float value = a.Float(1); a.FloatRef() /= value; break; }
        case 110: { int value = a.Int(1); a.IntRef() %= value; break; }
        case 111: {
            float rhs = a.Float(1), lhs = a.Float(0);
            float& destination = a.FloatRef();
            destination = ScriptRemainder(lhs, rhs);
            break;
        }

        case 122: {
            unsigned int limit = (unsigned int)a.Int(1);
            int& destination = a.IntRef();
            destination = g_EffectsRng.NextBounded(limit);
            break;
        }
        case 123: {
            float scale = a.Float(1);
            float& destination = a.FloatRef();
            destination = g_EffectsRng.NextScaledFloat(scale);
            break;
        }
        case 124: {
            float value = a.Float(1);
            float& destination = a.FloatRef();
            destination = Sin(value);
            break;
        }
        case 125: {
            float value = a.Float(1);
            float& destination = a.FloatRef();
            destination = Cos(value);
            break;
        }
        case 126: {
            float value = a.Float(1);
            float& destination = a.FloatRef();
            destination = CameraTangent(value);
            break;
        }
        case 127: {
            float value = a.Float(1);
            float& destination = a.FloatRef();
            destination = ScriptArcCos(value);
            break;
        }
        case 128: {
            float value = a.Float(1);
            float& destination = a.FloatRef();
            destination = ScriptArcTan(value);
            break;
        }
        case 129: {
            float value = a.Float(0);
            float& destination = a.FloatRef();
            destination = AddNormalizedAngle(value, 0.0f);
            break;
        }
        case 130: {
            unsigned short mask = ins.variableMask;
            float radius = ins.arguments[3].real;
            if (mask & 8) {
                radius = vm.ReadFloatOperand(radius);
                mask = ins.variableMask;
            }
            float angle = ins.arguments[2].real;
            if (mask & 4) {
                angle = vm.ReadFloatOperand(angle);
                mask = ins.variableMask;
            }
            float* y = vm.ResolveFloatOperand(&ins.arguments[1].real, mask, 1);
            float* x = vm.ResolveFloatOperand(&ins.arguments[0].real, ins.variableMask, 0);
            ScriptPolarComponents(x, y, angle, radius);
            break;
        }
        case 131: {
            Vec2 point;
            const float low = a.Float(2);
            const float high = a.Float(3);
            const float random = g_EffectsRng.NextSignedFloat();
            const float radius = random * (high - low) + low;
            const float angle = g_EffectsRng.NextSignedAngle();
            point.SetPolar(angle, radius);
            a.FloatRef(0) = point.x;
            a.FloatRef(1) = point.y;
            break;
        }

        // Conditional comparisons.
        case 202: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs == rhs) goto branchOnComparison; break; }
        case 203: { float lhs = a.Float(0), rhs = a.Float(1); if (lhs == rhs) goto branchOnComparison; break; }
        case 204: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs != rhs) goto branchOnComparison; break; }
        case 205: { float lhs = a.Float(0), rhs = a.Float(1); if (lhs != rhs) goto branchOnComparison; break; }
        case 206: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs < rhs) goto branchOnComparison; break; }
        case 207: { float lhs = a.Float(0), rhs = a.Float(1); if (lhs < rhs) goto branchOnComparison; break; }
        case 208: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs <= rhs) goto branchOnComparison; break; }
        case 209: { float lhs = a.Float(0), rhs = a.Float(1); if (lhs <= rhs) goto branchOnComparison; break; }
        case 210: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs > rhs) goto branchOnComparison; break; }
        case 211: { float lhs = a.Float(0), rhs = a.Float(1); if (lhs > rhs) goto branchOnComparison; break; }
        case 212: { int lhs = a.Int(0), rhs = a.Int(1); if (lhs >= rhs) goto branchOnComparison; break; }
        case 213: {
            float lhs = a.Float(0), rhs = a.Float(1);
            if (!(lhs >= rhs)) break;
        }
        branchOnComparison:
            a.Jump(2);
            continue;

        case 432: SetBits(vm.renderFlagsRaw, 0x800, (unsigned int)a.Int(0) << 11); break;

        case 500: {
            int script = a.ChildScript(slot);
            g_AnmManager->loaded[slot]->CreateChild(script, &vm, 0);
            break;
        }
        case 502: {
            int script = a.ChildScript(slot);
            g_AnmManager->loaded[slot]->CreateChild(script, &vm, 2);
            break;
        }
        case 501: {
            int script = a.ChildScript(slot);
            g_AnmManager->loaded[slot]->CreateChild(script, &vm, 4);
            break;
        }
        case 503: {
            int script = a.ChildScript(slot);
            g_AnmManager->loaded[slot]->CreateChild(script, &vm, 6);
            break;
        }
        case 504: {
            int script = a.ChildScript(slot);
            g_AnmManager->loaded[slot]->CreateFromVm(script, &vm, 0);
            break;
        }
        case 505: {
            AnmVm* child;
            {
                int script = a.ChildScript(slot);
                AnmId id = g_AnmManager->loaded[slot]->CreateChild(script, &vm, 0);
                child = id.Resolve();
            }
            goto setChildPosition;
        case 506: {
            int script = a.ChildScript(slot);
            AnmId id = g_AnmManager->loaded[slot]->CreateFromVm(script, &vm, 0);
            child = id.Resolve();
        }
        setChildPosition:
            child->positionOffset.x = a.Float(1);
            child->positionOffset.y = a.Float(2);
            break;
        }
        case 507: vm.renderFlags.ignoreParentScale = a.Int(0); break;
        case 508: {
            const int effect = a.Int(0);
            g_AnmEffectManager->ApplyEffect(effect, &vm, &vm);
            break;
        }
        case 509: {
            const AnmVm* parent = vm.parent;
            if (parent) {
                // The native copy includes the script variables and their
                // adjacent controls, ending just before the position offset.
                const size_t first = offsetof(AnmVm, intVariables);
                const size_t end = offsetof(AnmVm, positionOffset);
                static_assert(end - first == 0x40, "ANM inherited script state");
                memcpy(reinterpret_cast<unsigned char*>(&vm) + first,
                       reinterpret_cast<const unsigned char*>(parent) + first,
                       end - first);
            }
            break;
        }

        case 601:
            vm.anchorFlags.primitiveMode = 13;
            goto allocateStrip;
        case 602:
            vm.anchorFlags.primitiveMode = 14;
            goto allocateStrip;
        // Sprite selection and render-state instructions.
        case 300: {
            vm.anchorFlags.visible = 1;
            int sprite;
            if (vm.spriteCallback) {
                sprite = a.Int(0);
                sprite = g_AnmSpriteSelectors[vm.spriteCallback](&vm, sprite);
            } else {
                sprite = a.Int(0);
            }
            goto selectSprite;
        case 301:
            vm.anchorFlags.visible = 1;
            if (vm.spriteCallback) {
                unsigned int mask = ins.variableMask;
                sprite = a.Raw(0);
                if (mask & 1) {
                    sprite = vm.ReadIntOperand(sprite);
                    mask = ins.variableMask;
                }
                unsigned int count = (unsigned int)a.Raw(1);
                if (mask & 2) count = (unsigned int)vm.ReadIntOperand(count);
                const unsigned int callback = vm.spriteCallback;
                sprite += g_EffectsRng.Next32() % count;
                sprite = g_AnmSpriteSelectors[callback](&vm, sprite);
            } else {
                unsigned int mask = ins.variableMask;
                sprite = a.Raw(0);
                if (mask & 1) {
                    sprite = vm.ReadIntOperand(sprite);
                    mask = ins.variableMask;
                }
                unsigned int count = (unsigned int)a.Raw(1);
                if (mask & 2) count = (unsigned int)vm.ReadIntOperand(count);
                sprite += g_EffectsRng.Next32() % count;
            }
        selectSprite:
            if (sprite < 0) {
                g_AsciiManager->asciiAnm->SetSprite(&vm, 0x120);
            } else {
                g_AnmManager->loaded[vm.anmSlot]->SetSprite(&vm, sprite);
            }
            vm.spriteSetFrame = vm.scriptTime.current;
            break;
        }
        case 402: {
            vm.scale.x = a.Float(0);
            float last = a.Float(1);
            vm.anchorFlags.scaleDirty = 1;
            vm.scale.y = last;
            break;
        }
        case 403: vm.color.alpha = a.Int(0); break;
        case 404:
            vm.color.red = a.Int(0); vm.color.green = a.Int(1); vm.color.blue = a.Int(2);
            break;
        case 405: vm.secondaryColor.alpha = a.Int(0); break;
        case 406:
            vm.secondaryColor.red = a.Int(0); vm.secondaryColor.green = a.Int(1); vm.secondaryColor.blue = a.Int(2);
            break;
        case 434: {
            vm.secondaryScale.x = a.Float(0);
            float last = a.Float(1);
            vm.anchorFlags.scaleDirty = 1;
            vm.secondaryScale.y = last;
            break;
        }

        case 302:
            SetBits(vm.anchorFlagsRaw, 0x7C000000u, (unsigned int)a.Raw(0) << 26);
            if ((vm.anchorFlagsRaw & 0x7C000000u) == 0x28000000u) vm.InitializeRing();
            break;
        case 303: vm.anchorFlags.blendMode = a.Raw(0); break;
        case 304: vm.SetRenderMode((unsigned char)a.Raw(0)); break;
        case 305: SetBits(vm.anchorFlagsRaw, 0x2000, (unsigned int)a.Raw(0) << 13); break;
        case 306: SetBits(vm.anchorFlagsRaw, 0x8000, (unsigned int)a.Raw(0) << 15); break;
        case 307: vm.renderFlags.activeScript = (unsigned char)a.Raw(0); break;
        case 308: {
            const float flipped = vm.scale.x * -1.0f;
            vm.anchorFlagsRaw = (vm.anchorFlagsRaw ^ 0x800u) | 8u;
            vm.scale.x = flipped;
            break;
        }
        case 309: {
            const float flipped = vm.scale.y * -1.0f;
            vm.anchorFlagsRaw = (vm.anchorFlagsRaw ^ 0x1000u) | 8u;
            vm.scale.y = flipped;
            break;
        }
        case 310: vm.anchorFlags.visible = a.Raw(0); break;
        case 311: SetBits(vm.renderFlagsRaw, 0x2000, (unsigned int)a.Raw(0) << 13); break;
        case 312: {
            const unsigned int first = (unsigned int)a.Int(0);
            unsigned int flags = vm.renderFlagsRaw;
            flags ^= (flags ^ (first << 2)) & 0xCu;
            vm.renderFlagsRaw = flags;

            int second = a.Raw(1);
            if (ins.variableMask & 2) {
                second = vm.ReadIntOperand(second);
                flags = vm.renderFlagsRaw;
            }
            vm.renderFlagsRaw = flags ^ ((flags ^ (unsigned int)second) & 3u);
            break;
        }
        case 313: vm.renderFlags.resolutionMode = a.Int(0); break;
        case 314: vm.renderFlags.rotateWithParent = a.Int(0); break;
        case 315: SetBits(vm.renderFlagsRaw, 0x08000000, (unsigned int)(unsigned char)a.Raw(0) << 27); break;
        case 316: vm.anchorFlags.hierarchyEnabled = 1; break;
        case 317: vm.anchorFlags.hierarchyEnabled = 0; break;

        case 400:
            if (vm.anchorFlags.interpolatePositionOffset) vm.positionOffset = a.Position();
            else vm.position = a.Position();
            break;
        case 401: {
            vm.rotation.x = a.Float(0);
            vm.rotation.y = a.Float(1);
            float last = a.Float(2);
            vm.anchorFlags.rotationDirty = 1;
            vm.rotation.z = last;
            break;
        }
        case 407: {
            vm.positionInterpolation.SetDuration(a.Int(0));
            vm.positionInterpolation.SetTangentStart(zero3);
            vm.positionInterpolation.SetTangentEnd(zero3);
            vm.positionInterpolation.SetMode(a.Raw(1));
            vm.positionInterpolation.SetInitial(vm.anchorFlags.interpolatePositionOffset ? vm.positionOffset : vm.position);
            Vec3 goal = a.Triple(2);
            vm.positionInterpolation.SetGoal(goal);
            vm.positionInterpolation.Reset();
            break;
        }
        case 408: {
            AnmRgb start(vm.color.red, vm.color.green, vm.color.blue);
            unsigned char blue = (unsigned char)a.Int(4);
            unsigned char green = (unsigned char)a.Int(3);
            unsigned char red = (unsigned char)a.Int(2);
            AnmRgb goal(red, green, blue);
            const int duration = a.Int(0);
            vm.StartColorInterpolation(duration, (unsigned char)a.Raw(1), start, goal);
            break;
        }
        case 409: {
            const unsigned char goal = a.Int(2);
            const int duration = a.Int(0);
            vm.StartAlphaInterpolation(duration, (unsigned char)a.Raw(1), vm.color.alpha, goal);
            break;
        }
        case 410: {
            Vec3 goal = a.Triple(2);
            BeginVectorInterpolation(vm.rotationInterpolation, a.Int(0), a.Raw(1), vm.rotation, goal, zero3, zero3);
            vm.anchorFlags.rotationDirty = 1;
            break;
        }
        case 411: {
            Angle goal, initial, zero;
            goal.InitializeNormalized(a.Float(2));
            initial.InitializeNormalized(vm.rotation.z);
            zero.InitializeNormalized(0.0f);
            AngleInterpolator& i = vm.angleInterpolation;
            i.SetDuration(a.Int(0)); i.SetTangentStart(zero); i.SetTangentEnd(zero);
            i.SetMode(a.Raw(1)); i.SetInitial(initial); i.SetGoal(goal); i.Reset();
            vm.anchorFlags.rotationDirty = 1;
            break;
        }
        case 412: {
            Vec2 goal = a.Pair(2);
            const int duration = a.Int(0);
            vm.StartScaleInterpolation(duration, (unsigned char)a.Raw(1), vm.scale, goal);
            vm.anchorFlags.scaleDirty = 1;
            break;
        }
        case 413: {
            AnmRgb start(vm.secondaryColor.red, vm.secondaryColor.green, vm.secondaryColor.blue);
            unsigned char blue = (unsigned char)a.Int(4);
            unsigned char green = (unsigned char)a.Int(3);
            unsigned char red = (unsigned char)a.Int(2);
            AnmRgb goal(red, green, blue);
            const int duration = a.Int(0);
            vm.StartSecondaryColorInterpolation(duration, (unsigned char)a.Raw(1), start, goal);
            break;
        }
        case 414: {
            const unsigned char goal = a.Int(2);
            const int duration = a.Int(0);
            vm.StartSecondaryAlphaInterpolation(duration, (unsigned char)a.Raw(1), vm.secondaryColor.alpha, goal);
            break;
        }
        case 415: {
            float z = a.Float(2);
            float y = a.Float(1);
            float x = a.Float(0);
            vm.SetAngularVelocity(x, y, z);
            break;
        }
        case 416: {
            float y = a.Float(1);
            float x = a.Float(0);
            vm.SetScaleVelocity(x, y);
            break;
        }
        case 417: {
            const int duration = a.Int(1);
            vm.StartAlphaInterpolation(duration, 0, vm.color.alpha, (unsigned char)a.Raw(0));
            break;
        }
        case 418: {
            UpdateQuadUvs(vm);
            break;
        }
        case 419: SetBits(vm.renderFlagsRaw, 0x8000, (unsigned int)a.Int(0) << 15); break;
        case 420: {
            Vec3 startTangent;
            startTangent.x = a.Float(1); startTangent.y = a.Float(2); startTangent.z = a.Float(3);
            Vec3 endTangent;
            endTangent.x = a.Float(7); endTangent.y = a.Float(8); endTangent.z = a.Float(9);
            Vec3Interpolator& interpolation = vm.positionInterpolation;
            interpolation.SetDuration(a.Int(0));
            interpolation.SetTangentStart(startTangent);
            interpolation.SetTangentEnd(endTangent);
            interpolation.SetMode(8);
            interpolation.SetInitial(vm.anchorFlags.interpolatePositionOffset ? vm.positionOffset : vm.position);
            Vec3 goal = a.Triple(4);
            interpolation.SetGoal(goal);
            interpolation.Reset();
            break;
        }
        case 421: {
            unsigned short anchor;
            const unsigned char* words = reinterpret_cast<const unsigned char*>(&ins.arguments[0]);
            memcpy(&anchor, words, sizeof(anchor));
            vm.anchorFlagsRaw ^= (vm.anchorFlagsRaw ^ ((unsigned int)anchor << 22)) & 0x00C00000u;
            memcpy(&anchor, words + sizeof(anchor), sizeof(anchor));
            unsigned int flags = vm.anchorFlagsRaw;
            flags ^= (flags ^ ((unsigned int)anchor << 24)) & 0x03000000u;
            vm.anchorFlagsRaw = flags;
            break;
        }
        case 422:
            vm.position = vm.inheritedPosition;
            vm.inheritedPosition.x = 0.0f;
            vm.inheritedPosition.y = 0.0f;
            vm.inheritedPosition.z = 0.0f;
            break;
        case 423: SetBits(vm.anchorFlagsRaw, 0xE0000, (unsigned int)(unsigned char)a.Raw(0) << 17); break;
        case 424: SetBits(vm.renderFlagsRaw, 0x200, (unsigned int)(unsigned char)a.Raw(0) << 9); break;
        case 425: {
            float velocity = a.Float(0);
            vm.renderFlagsRaw |= 0x04000000;
            vm.uvScrollVelocity.x = velocity;
            break;
        }
        case 426: {
            float velocity = a.Float(0);
            vm.renderFlagsRaw |= 0x04000000;
            vm.uvScrollVelocity.y = velocity;
            break;
        }
        case 427:
            BeginScrollInterpolation(a, vm.uScrollInterpolation, vm.uvScrollVelocity.x);
            break;
        case 428:
            BeginScrollInterpolation(a, vm.vScrollInterpolation, vm.uvScrollVelocity.y);
            break;
        case 429: {
            vm.uvScale.x = a.Float(0);
            float last = a.Float(1);
            vm.anchorFlags.uvScaleDirty = 1;
            vm.uvScale.y = last;
            break;
        }
        case 430: {
            Vec2 goal = a.Pair(2);
            const int duration = a.Int(0);
            vm.StartUvScaleInterpolation(duration, (unsigned char)a.Raw(1), vm.uvScale, goal);
            vm.anchorFlags.uvScaleDirty = 1;
            break;
        }
        case 431: SetBits(vm.renderFlagsRaw, 0x400, (unsigned int)(unsigned char)a.Raw(0) << 10); break;
        case 433: {
            Vec3Interpolator& interpolation = vm.positionInterpolation;
            interpolation.SetDuration(a.Int(0));
            interpolation.SetTangentStart(zero3);
            interpolation.SetTangentEnd(zero3);
            interpolation.SetMode(a.Raw(1));
            interpolation.SetInitial(vm.anchorFlags.interpolatePositionOffset ? vm.positionOffset : vm.position);
            float radius = a.Float(3), angle = a.Float(2);
            Vec2 point;
            point.SetPolar(angle, radius);
            Vec3 goal = {point.x, point.y, 0.0f};
            interpolation.SetGoal(goal);
            interpolation.Reset();
            break;
        }
        case 435: {
            Vec2 goal = a.Pair(2);
            const int duration = a.Int(0);
            vm.StartSecondaryScaleInterpolation(duration, (unsigned char)a.Raw(1), vm.scale, goal);
            vm.anchorFlags.scaleDirty = 1;
            break;
        }
        case 436: vm.anchorOffset.x = a.Float(0); vm.anchorOffset.y = a.Float(1); break;
        case 437: SetBits(vm.renderFlagsRaw, 0x70, (unsigned int)a.Int(0) << 4); break;
        case 438: vm.renderFlags.coordinateMode = (unsigned char)a.Raw(0); break;

        case 439:
            SetBits(vm.renderFlagsRaw, 0x40000000, (unsigned int)a.Raw(0) << 30);
            vm.unknown53C = ins.arguments[1].real;
            vm.unknown540 = ins.arguments[2].real;
            break;

        case 600:
            vm.anchorFlags.primitiveMode = 9;
        allocateStrip:
            vm.AllocateCustomData(a.Int(0) * 56);
            break;
        case 610:
            vm.anchorFlags.primitiveMode = 25;
            goto allocateRibbon;
        case 609:
            vm.anchorFlags.primitiveMode = 24;
        allocateRibbon:
            vm.AllocateCustomData(a.Int(0) * 48);
            break;
        case 606:
            vm.anchorFlags.primitiveMode = 20;
            goto setPrimitiveSize;
        case 607:
            vm.anchorFlags.primitiveMode = 21;
            goto setPrimitiveSize;
        case 608:
            vm.anchorFlags.primitiveMode = 22;
            goto setPrimitiveSize;
        case 613:
            vm.anchorFlags.primitiveMode = 26;
            goto setPrimitiveSize;
        case 612:
            vm.anchorFlags.primitiveMode = 27;
            goto setPrimitiveSize;
        case 614:
            vm.anchorFlags.primitiveMode = 28;
            goto setPrimitiveSize;
        case 603:
            vm.anchorFlags.primitiveMode = 16;
        setPrimitiveSize:
            vm.spriteSize.x = a.Float(0);
            vm.spriteSize.y = a.Float(1);
            break;
        case 605:
            vm.anchorFlags.primitiveMode = 18;
            goto setPrimitiveWidth;
        case 604:
            vm.anchorFlags.primitiveMode = 17;
        setPrimitiveWidth:
            vm.spriteSize.x = a.Float(0);
            vm.intVariables[0] = a.Int(1);
            break;
        case 611:
            vm.anchorFlags.primitiveMode = 19;
            vm.spriteSize.x = a.Float(0);
            vm.spriteSize.y = a.Float(1);
            vm.intVariables[0] = a.Int(2);
            break;
        default:
            // The two native dispatch tables map all remaining opcode values
            // to the common byte-length advance path.
            break;
        }

        vm.instructionOffset += ins.length;
    }

updateFrame:
    if (vm.renderFlagsRaw & 0x4000000) {
        vm.UpdateMotion();
    }
    if (vm.anchorFlagsRaw & 0x8000) {
        vm.inheritedPosition.x += g_AnmInheritedPositionDelta.x;
        vm.inheritedPosition.y = g_AnmInheritedPositionDelta.y + vm.inheritedPosition.y;
        vm.inheritedPosition.z += g_AnmInheritedPositionDelta.z;
    }
    if (vm.renderFlagsRaw & 0x8000) {
        UpdateQuadUvs(vm);
    }
    vm.UpdateInterpolators();
    vm.UpdateStripVertices();
    {
        AnmTickCallback callback = g_AnmPostTickCallbacks[vm.postTickCallback];
        if (callback && callback(&vm)) {
            goto removeVm;
        }
    }
    vm.scriptTime++;

endFrame:
    SetAnmGameSpeed(g_AnmGameSpeed, savedSpeed);
    return 0;

removeVm:
    SetAnmGameSpeed(g_AnmGameSpeed, savedSpeed);
    return 1;
}

} // namespace th18
