// Behaviour test for CWorld::EACloseHeroInformationScreen (0x0062B3F0): nothing while the player views the hero (mode 47) or the creature is
// dead / missing; else remove the hero-info player modes, unpause once if the flag was set, set it, close the screens, and show the trade warning
// only when the creature has the trade component.
#include <cstdio>
static int g_log[8]; static int g_n = 0; static bool g_flag = false;
struct Trade { void ShowWarningIfNeeded() { g_log[g_n++] = 5; } };
struct Hero { bool dead; bool has; Trade t; bool GetTC(Trade** out) { if (!has) return false; *out = &t; return true; } };
struct Player { int mode; Hero* hero; bool HasMode(int m) { return mode == m; } Hero* GetPControlledCreature() { return hero; } };
struct World { bool paused; Player* p;
    void SetAsPaused(bool b) { paused = b; g_log[g_n++] = 2; }
    void Action() { Player* pl = p; if (pl->HasMode(47)) return; Hero* h = pl->GetPControlledCreature(); if (!h || h->dead) return;
        g_log[g_n++] = 1; if (g_flag) SetAsPaused(false); g_flag = true; g_log[g_n++] = 3;
        Trade* t; if (pl->GetPControlledCreature()->GetTC(&t)) t->ShowWarningIfNeeded(); } };
int main()
{
    Hero h; h.dead = false; h.has = true; Player p; p.mode = 0; p.hero = &h; World w; w.paused = true; w.p = &p;
    w.Action(); bool ok = g_n == 3 && g_log[0] == 1 && g_log[1] == 3 && g_log[2] == 5 && w.paused && g_flag;
    g_n = 0; w.Action(); ok = ok && g_n == 4 && g_log[1] == 2 && !w.paused;
    g_n = 0; p.mode = 47; w.Action(); ok = ok && g_n == 0;
    p.mode = 0; h.dead = true; w.Action(); ok = ok && g_n == 0;
    std::printf(ok ? "0062b3f0_TEST PASS\n" : "0062b3f0_TEST FAIL\n");
    return ok ? 0 : 1;
}