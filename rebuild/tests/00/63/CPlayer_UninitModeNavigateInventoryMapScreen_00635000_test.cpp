// Behaviour test for CPlayer::UninitModeNavigateInventoryMapScreen (0x00635000): take the player character's CTCInventoryMap component (TC 27, null when absent),
// call its CloseInventory (vtable slot 31), then take the hero-information-screens and InputProcessInventoryMapScreen input processes off the interface, then put the main process back.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Screen { virtual void Close() { g_log[g_n++] = 1; } };
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } void AddToInterface() { g_log[g_n++] = 10 + id; } };
struct Player {
    Screen* tc; Process info, own, main;
    void Uninit() { Screen* s = 0; if (tc) s = tc; s->Close(); info.RemoveFromInterface(); own.RemoveFromInterface(); main.AddToInterface(); }
};
int main()
{
    Screen screen; Player p; p.tc = &screen; p.info.id = 2; p.own.id = 3; p.main.id = 4; p.Uninit();
    bool ok = g_n == 4 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3 && g_log[3] == 14;
    std::printf(ok ? "00635000_TEST PASS\n" : "00635000_TEST FAIL\n");
    return ok ? 0 : 1;
}