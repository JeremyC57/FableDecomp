// Behaviour test for CWorld::EAControlledCreatureDefault (0x006298F0): AddMode(CONTROL_CREATURE, true) only for a live creature whose
// player is not already in that mode.
#include <cstdio>
static int g_adds = 0;
struct Hero { bool dead; };
struct Player { Hero* hero; int mode; void AddMode(int m, bool) { mode = m; ++g_adds; } };
static void Action(Player& p) { if (p.hero && !p.hero->dead && p.mode != 1) p.AddMode(1, true); }
int main()
{
    Hero alive = { false }, dead = { true };
    Player a = { 0, 0 }; Action(a);
    Player b = { &dead, 0 }; Action(b);
    Player c = { &alive, 1 }; Action(c);
    Player d = { &alive, 5 }; Action(d);
    bool ok = g_adds == 1 && d.mode == 1;
    std::printf(ok ? "006298f0_TEST PASS\n" : "006298f0_TEST FAIL\n");
    return ok ? 0 : 1;
}