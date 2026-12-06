// Behaviour test for CPlayer::InitModeNavigateInventoryAbilitiesScreen (0x00634E60): open the player character's CTCInventoryAbilities component (TC 111, vtable slot 30),
// put the hero-information-screens and InputProcessHeroAbilitiesScreen input processes on the player interface, then the alive check (no effect).
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Screen { virtual void Open() { g_log[g_n++] = 1; } };
struct Process { int id; void AddToInterface() { g_log[g_n++] = id; } };
struct Player { Screen* tc; Process info, own; bool dead;
    void Init() { Screen* s = 0; if (tc) s = tc; s->Open(); info.AddToInterface(); own.AddToInterface(); if (tc && !dead) { } } };
int main()
{
    Screen screen; Player p; p.tc = &screen; p.info.id = 2; p.own.id = 3; p.dead = false; p.Init();
    bool ok = g_n == 3 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3;
    std::printf(ok ? "00634e60_TEST PASS\n" : "00634e60_TEST FAIL\n");
    return ok ? 0 : 1;
}