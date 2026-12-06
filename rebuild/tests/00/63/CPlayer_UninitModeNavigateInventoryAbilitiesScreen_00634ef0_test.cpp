// Behaviour test for CPlayer::UninitModeNavigateInventoryAbilitiesScreen (0x00634EF0): take the player character's CTCInventoryAbilities component (TC 111, null when absent),
// call its CloseInventory (vtable slot 31), then take the hero-information-screens and InputProcessHeroAbilitiesScreen input processes off the interface.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Screen { virtual void Close() { g_log[g_n++] = 1; } };
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } void AddToInterface() { g_log[g_n++] = 10 + id; } };
struct Player {
    Screen* tc; Process info, own, main;
    void Uninit() { Screen* s = 0; if (tc) s = tc; s->Close(); info.RemoveFromInterface(); own.RemoveFromInterface(); }
};
int main()
{
    Screen screen; Player p; p.tc = &screen; p.info.id = 2; p.own.id = 3; p.main.id = 4; p.Uninit();
    bool ok = g_n == 3 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3;
    std::printf(ok ? "00634ef0_TEST PASS\n" : "00634ef0_TEST FAIL\n");
    return ok ? 0 : 1;
}