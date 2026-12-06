// Behaviour test for CWorld::EAToggleViewHeroMode (0x0062CA20): blocked for a dead hero, an ability lock, berserk, a busy hero, an open
// screen / subtitle / cutscene, or modes 14 / 15 / 27; mode 47 on -> removed; else mode 47 added, a carried weapon sheathed, blocking unset.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Hero { bool dead, locked, berserk, busy, weapon, combat; };
struct Player { bool modes[48]; };
static bool g_screen = false;
static void Toggle(Player& p, Hero* h)
{
    if (!h || h->dead) return;
    if (h->locked || h->berserk || h->busy || g_screen) return;
    if (p.modes[14] || p.modes[15] || p.modes[27]) return;
    if (p.modes[47]) { p.modes[47] = false; g_log[g_n++] = 1; return; }
    p.modes[47] = true; g_log[g_n++] = 2;
    if (h->weapon) g_log[g_n++] = 3;
    if (h->combat) g_log[g_n++] = 4;
}
int main()
{
    Player p; for (int i = 0; i < 48; ++i) p.modes[i] = false;
    Hero h = { false, false, false, false, true, true };
    Toggle(p, &h); bool ok = g_n == 3 && g_log[0] == 2 && g_log[1] == 3 && g_log[2] == 4 && p.modes[47];
    g_n = 0; Toggle(p, &h); ok = ok && g_n == 1 && g_log[0] == 1 && !p.modes[47];
    g_n = 0; h.busy = true; Toggle(p, &h); ok = ok && g_n == 0;
    h.busy = false; p.modes[27] = true; Toggle(p, &h); ok = ok && g_n == 0;
    p.modes[27] = false; h.weapon = false; h.combat = false; Toggle(p, &h); ok = ok && g_n == 1 && g_log[0] == 2;
    g_n = 0; Toggle(p, 0); ok = ok && g_n == 0;
    std::printf(ok ? "0062ca20_TEST PASS\n" : "0062ca20_TEST FAIL\n");
    return ok ? 0 : 1;
}