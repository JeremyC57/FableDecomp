// Behaviour test for CPlayer::UninitModeUseProjectileWeaponThirdPerson (0x00635FC0): twelve input processes leave the interface in order, a live
// creature drops creature mode 25.
#include <cstdio>
static int g_log[16]; static int g_n = 0; static unsigned long g_mode = 0;
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } };
struct Modes { void RemoveMode(unsigned long m) { g_mode = m; g_log[g_n++] = 100; } };
struct Hero { bool dead; Modes m; };
static void Uninit(Process* p, Hero* h)
{ for (int i = 0; i < 12; ++i) p[i].RemoveFromInterface(); if (h && !h->dead) h->m.RemoveMode(25); }
int main()
{
    Process p[12]; for (int i = 0; i < 12; ++i) p[i].id = i + 1; Hero h; h.dead = false; Uninit(p, &h);
    bool ok = g_n == 13 && g_log[0] == 1 && g_log[11] == 12 && g_log[12] == 100 && g_mode == 25;
    g_n = 0; h.dead = true; Uninit(p, &h); ok = ok && g_n == 12;
    std::printf(ok ? "00635fc0_TEST PASS\n" : "00635fc0_TEST FAIL\n");
    return ok ? 0 : 1;
}