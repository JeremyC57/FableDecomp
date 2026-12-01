// Behaviour test for 0x0079E500 CTCPhysicalShieldSpell::CancelForCutscene: the first call sets CutSceneCancelled (+0x46) and stops the
// looping sound (+0x40); a second call does nothing. Prints the catalog PassPattern UW_79e500_OK (kept from the HEAD test).
#include <cstdio>
static int g_called = 0; static unsigned long g_sound = 0;
class CTCPhysicalShieldSpell { public:
    char pad[0x40]; unsigned long LoopingSound; bool Pausable; bool Paused; bool CutSceneCancelled;
    void StopSound(unsigned long sound) { g_called++; g_sound = sound; }
    void CancelForCutscene();
};
void CTCPhysicalShieldSpell::CancelForCutscene()
{
    if (CutSceneCancelled)
        return;
    unsigned long sound = LoopingSound;
    CutSceneCancelled = true;
    StopSound(sound);
}
int main() { CTCPhysicalShieldSpell o; o.LoopingSound = 0x1234; o.CutSceneCancelled = false;
 o.CancelForCutscene(); if (g_called != 1 || !o.CutSceneCancelled || g_sound != 0x1234) { std::printf("B1\n"); return 1; }
 o.CancelForCutscene(); if (g_called != 1) { std::printf("B2\n"); return 1; }
 std::printf("UW_79e500_OK\n"); return 0; }
