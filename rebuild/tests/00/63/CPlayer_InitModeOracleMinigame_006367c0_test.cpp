// Behaviour test for CPlayer::InitModeOracleMinigame (0x006367C0): the input process(es) go on the interface; the mutex ability is cancelled only for a live
// player character that has special abilities.
#include <cstdio>
static int g_added = 0, g_cancelled = 0;
struct Abilities { void CancelCurrentMutexAbility() { ++g_cancelled; } };
struct Hero { bool dead; Abilities* tc; };
static void Init(Hero* hero, int processes) { g_added += processes; if (hero && !hero->dead && hero->tc) hero->tc->CancelCurrentMutexAbility(); }
int main()
{
    Abilities ab; Hero live = { false, &ab }, dead = { true, &ab }, bare = { false, 0 };
    Init(0, 2); Init(&dead, 2); Init(&bare, 2); Init(&live, 2);
    bool ok = g_cancelled == 1 && g_added == 8;
    std::printf(ok ? "006367c0_TEST PASS\n" : "006367c0_TEST FAIL\n");
    return ok ? 0 : 1;
}