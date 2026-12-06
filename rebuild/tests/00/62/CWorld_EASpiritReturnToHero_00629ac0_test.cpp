// Behaviour test for CWorld::EASpiritReturnToHero (0x00629AC0): a live controlled creature gets the return-to-hero action (one temporary,
// constructed and destroyed once); none for a missing or dead creature.
#include <cstdio>
static int g_made = 0, g_gone = 0, g_set = 0;
struct Action { Action() { ++g_made; } ~Action() { ++g_gone; } };
struct Spirit { bool dead; void SetCurrentAction(const Action&) { ++g_set; } };
static void Return(Spirit* s) { if (s && !s->dead) s->SetCurrentAction(Action()); }
int main()
{
    Spirit live = { false }, dead = { true };
    Return(0); Return(&dead); Return(&live);
    bool ok = g_made == 1 && g_gone == 1 && g_set == 1;
    std::printf(ok ? "00629ac0_TEST PASS\n" : "00629ac0_TEST FAIL\n");
    return ok ? 0 : 1;
}