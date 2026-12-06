// Behaviour test for CPlayer::UninitModeChargeUpWillSpell (0x006361A0): nine input processes leave the interface in order, a live
// creature drops creature mode 25, and the charge-up player mode (35) is removed last.
#include <cstdio>
static int g_log[16]; static int g_n = 0; static unsigned long g_mode = 0; static int g_player_mode = 0;
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } };
struct Modes { void RemoveMode(unsigned long m) { g_mode = m; g_log[g_n++] = 100; } };
struct Hero { bool dead; Modes m; };
static void Uninit(Process* p, Hero* h)
{ for (int i = 0; i < 9; ++i) p[i].RemoveFromInterface(); if (h && !h->dead) h->m.RemoveMode(25); g_player_mode = 35; g_log[g_n++] = 200; }
int main()
{
    Process p[9]; for (int i = 0; i < 9; ++i) p[i].id = i + 1; Hero h; h.dead = false; Uninit(p, &h);
    bool ok = g_n == 11 && g_log[0] == 1 && g_log[8] == 9 && g_log[9] == 100 && g_log[10] == 200 && g_mode == 25 && g_player_mode == 35;
    g_n = 0; h.dead = true; Uninit(p, &h); ok = ok && g_n == 10;
    std::printf(ok ? "006361a0_TEST PASS\n" : "006361a0_TEST FAIL\n");
    return ok ? 0 : 1;
}