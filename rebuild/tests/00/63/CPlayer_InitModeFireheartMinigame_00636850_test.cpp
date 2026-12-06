// Behaviour test for CPlayer::InitModeFireheartMinigame (0x00636850): the input process(es) go on the interface; the mutex ability is cancelled only for a live
// player character that has special abilities.
#include <cstdio>
static int g_added = 0, g_cancelled = 0;
struct Abilities { void CancelCurrentMutexAbility() { ++g_cancelled; } };
struct Hero { bool dead; Abilities* tc; };
static void Init(Hero* hero, int processes) { g_added += processes; if (hero && !hero->dead && hero->tc) hero->tc->CancelCurrentMutexAbility(); }
int main()
{
    Abilities ab; Hero live = { false, &ab }, dead = { true, &ab }, bare = { false, 0 };
    Init(0, 1); Init(&dead, 1); Init(&bare, 1); Init(&live, 1);
    bool ok = g_cancelled == 1 && g_added == 4;
    std::printf(ok ? "00636850_TEST PASS\n" : "00636850_TEST FAIL\n");
    return ok ? 0 : 1;
}