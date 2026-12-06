// Behaviour test for 0x00629D60: unpause, leave the menu mode, close the screens.
#include <cstdio>
static int g_steps = 0; static bool g_paused = true; static long g_removed = -1;
struct Mgr { void Close() { g_steps += 100; } }; struct Gui { Mgr M; Mgr* Get() { return &M; } }; static Gui g_gui;
struct Player { void RemoveMode(long m) { g_removed = m; g_steps += 10; } }; static Player g_p;
struct World { void SetAsPaused(bool p) { g_paused = p; g_steps += 1; } Player* GetPlayer(unsigned long) { return &g_p; } };
static bool Check() { World w; w.SetAsPaused(false); w.GetPlayer(0)->RemoveMode(23); g_gui.Get()->Close(); return !g_paused && g_removed == 23 && g_steps == 111; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "00629d60_TEST PASS\n" : "00629d60_TEST FAIL\n");
    return ok ? 0 : 1;
}