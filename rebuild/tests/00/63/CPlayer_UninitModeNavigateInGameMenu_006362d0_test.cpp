// Behaviour test for CPlayer::UninitModeNavigateInGameMenu (0x006362D0): a live creature closes its in-game menu (when it has one) and
// stops blocking; a dead or missing creature does neither; the in-game-menu input process always leaves the interface, last.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Menu { void CloseInGameMenu() { g_log[g_n++] = 1; } };
struct Combat { void UnsetBlocking() { g_log[g_n++] = 2; } };
struct Hero { bool dead, hasMenu; Menu m; Combat c; };
struct Process { void RemoveFromInterface() { g_log[g_n++] = 3; } };
static void Uninit(Hero* h, Process& p) { if (h && !h->dead) { if (h->hasMenu) h->m.CloseInGameMenu(); if (!h->dead) h->c.UnsetBlocking(); } p.RemoveFromInterface(); }
int main()
{
    Process p; Hero h; h.dead = false; h.hasMenu = true; Uninit(&h, p);
    bool ok = g_n == 3 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3;
    g_n = 0; h.dead = true; Uninit(&h, p); ok = ok && g_n == 1 && g_log[0] == 3;
    g_n = 0; Uninit(0, p); ok = ok && g_n == 1;
    std::printf(ok ? "006362d0_TEST PASS\n" : "006362d0_TEST FAIL\n");
    return ok ? 0 : 1;
}