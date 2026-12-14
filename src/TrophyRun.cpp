#include "TrophyNotice.hpp"
#include "AbilityCards.hpp"
#include "CardDefinition.hpp"

namespace th18 {

struct CardDescription {
    char name[0x1C0];
};
extern CardDescription* g_CardDescriptions; // 0x004CF29C

extern void __stdcall PlaySound(int id, int unused); // 0x00476BE0

// 0x00419170
int TrophyNotice::Run()
{
    if (g_AbilityCardManager == NULL || !g_AbilityCardManager->initialized) {
        return kContinue;
    }
    switch (state) {
    case 0:
        if (queue.count != 0) {
            if (queue.count > 0 && (queue.entries[0] & 0xff00) && delay == 0) {
                return kContinue;
            }
            unsigned int item = queue.Pop();
            SetState(1);
            banner = anm->CreateOverlayScript(((item & 0xff00) != 0) + 1, 0);
            name = anm->CreateOverlayScript(10, 0);
            caption = anm->CreateOverlayScript(11, 0);
            int id = item & 0xff;
            g_AnmManager->DrawTextCentered(name.Resolve(), 0x80c0c0, 0, 9, 0,
                                           "\x81\x77%s\x81\x78", g_CardDescriptions[id].name);
            g_AnmManager->DrawTextCentered(caption.Resolve(), 0x80c0c0, 0, 9, 0,
                                           "\x82\xf0\x8e\xe8\x82\xc9\x93\xfc\x82\xea\x82\xbd\x81\x49");
            PlaySound(0x52, 0);
            int sprite = LookupCardDefinition(id)->trophySprite;
            AnmLoaded* abilityAnm = g_AbilityCardManager->cardAnm;
            AnmVm* vm = banner.FindChild(3, 0);
            abilityAnm->SetSprite(vm, sprite);
            vm->spriteAnmSlot = abilityAnm->slot;
        }
        // fall through
    case 1:
        if (timer.current >= 240) {
            SetState(queue.count == 0 ? 2 : 0);
        }
        break;
    case 2:
        Destroy(0);
        return kContinue;
    }
    timer++;
    return kContinue;
}

} // namespace th18
