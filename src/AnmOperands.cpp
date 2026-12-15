#include "AnmVm.hpp"
#include "Rng.hpp"

namespace th18 {

// These vectors are the engine-space values exposed by the operand resolver.
// Their larger enclosing game object has not yet been recovered.
extern Vec3 g_AnmOperandBase; // 0x004CD478
extern Vec3 g_AnmOperandOffset; // 0x004CD4B4
extern Vec3 g_AnmOperandVector; // 0x004CD49C

// RunScript calls all four operand resolvers out of line.
__declspec(noinline) float AnmVm::ReadFloatOperand(float operand)
{
    switch ((int)operand) {
    case 10000: return (float)intVariables[0];
    case 10001: return (float)intVariables[1];
    case 10002: return (float)intVariables[2];
    case 10003: return (float)intVariables[3];
    case 10004: return floatVariables[0];
    case 10005: return floatVariables[1];
    case 10006: return floatVariables[2];
    case 10007: return floatVariables[3];
    case 10033: return floatVariables[4];
    case 10034: return floatVariables[5];
    case 10035: return floatVariables[6];
    case 10008: return (float)additionalIntVariables[0];
    case 10009: return (float)additionalIntVariables[1];
    case 10011: {
        float scale = randomScaleOne;
        return scale * g_EffectsRng.NextUnitFloat();
    }
    case 10012: {
        float scale = randomScaleOne;
        return scale * g_EffectsRng.NextSignedFloat();
    }
    case 10010: {
        float scale = randomScalePi;
        return scale * g_EffectsRng.NextSignedFloat();
    }
    case 10013: return position.x;
    case 10014: return position.y;
    case 10015: return position.z;
    case 10023: return rotation.x;
    case 10024: return rotation.y;
    case 10025: return rotation.z;
    case 10026: return GetRotation()->z;
    case 10016: return g_AnmOperandBase.x + g_AnmOperandOffset.x;
    case 10017: return g_AnmOperandBase.y + g_AnmOperandOffset.y;
    case 10018: return g_AnmOperandBase.z + g_AnmOperandOffset.z;
    case 10019: return g_AnmOperandVector.x;
    case 10020: return g_AnmOperandVector.y;
    case 10021: return g_AnmOperandVector.z;
    case 10027: return randomScaleOne;
    case 10028: return randomScalePi;
    case 10029: return (float)textureCycles;
    case 10022: return (float)g_EffectsRng.Next32();
    case 10031: {
        float scale = randomScaleOne;
        return scale * g_ReplayRng.NextUnitFloat();
    }
    case 10032: {
        float scale = randomScaleOne;
        return scale * g_ReplayRng.NextSignedFloat();
    }
    case 10030: {
        float scale = randomScalePi;
        return scale * g_ReplayRng.NextSignedFloat();
    }
    default: return operand;
    }
}

__declspec(noinline) int AnmVm::ReadIntOperand(int operand)
{
    switch (operand) {
    case 10000: return intVariables[0];
    case 10001: return intVariables[1];
    case 10002: return intVariables[2];
    case 10003: return intVariables[3];
    case 10004: return (int)floatVariables[0];
    case 10005: return (int)floatVariables[1];
    case 10006: return (int)floatVariables[2];
    case 10007: return (int)floatVariables[3];
    case 10033: return (int)floatVariables[4];
    case 10034: return (int)floatVariables[5];
    case 10035: return (int)floatVariables[6];
    case 10008: return additionalIntVariables[0];
    case 10009: return additionalIntVariables[1];
    case 10027: return (int)randomScaleOne;
    case 10028: return (int)randomScalePi;
    case 10029: return textureCycles;
    case 10022: return g_EffectsRng.NextBounded(textureCycles);
    default: return operand;
    }
}

__declspec(noinline) float* AnmVm::ResolveFloatOperand(float* operand, unsigned short variableMask, int argument)
{
    if (variableMask & (1u << argument)) {
        switch ((int)*operand) {
        case 10004: return &floatVariables[0];
        case 10005: return &floatVariables[1];
        case 10006: return &floatVariables[2];
        case 10007: return &floatVariables[3];
        case 10013: return &position.x;
        case 10014: return &position.y;
        case 10015: return &position.z;
        case 10023: return &rotation.x;
        case 10024: return &rotation.y;
        case 10025: return &rotation.z;
        case 10033: return &floatVariables[4];
        case 10034: return &floatVariables[5];
        case 10035: return &floatVariables[6];
        case 10027: return &randomScaleOne;
        case 10028: return &randomScalePi;
        }
    }
    return operand;
}

__declspec(noinline) int* AnmVm::ResolveIntOperand(int* operand, unsigned short variableMask, int)
{
    if (variableMask & 1) {
        switch (*operand) {
        case 10000: return &intVariables[0];
        case 10001: return &intVariables[1];
        case 10002: return &intVariables[2];
        case 10003: return &intVariables[3];
        case 10008: return &additionalIntVariables[0];
        case 10009: return &additionalIntVariables[1];
        case 10029: return &textureCycles;
        }
    }
    return operand;
}

} // namespace th18
