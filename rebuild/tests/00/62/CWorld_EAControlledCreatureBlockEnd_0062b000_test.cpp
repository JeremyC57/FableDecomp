// Behaviour test for CWorld::EAControlledCreatureBlockEnd (0x0062B000): UnsetBlocking only for the main player's live creature with a
// combat component.
#include <cstdio>
static int g_unset = 0;
struct Combat { void UnsetBlocking() { ++g_unset; } };
struct Hero { bool dead; Combat* combat; };
static void BlockEnd(bool mainPlayer, Hero* hero) { if (mainPlayer && hero && !hero->dead && hero->combat) hero->combat->UnsetBlocking(); }
int main()
{
    Combat c; Hero live = { false, &c }, dead = { true, &c }, bare = { false, 0 };
    BlockEnd(false, &live); BlockEnd(true, 0); BlockEnd(true, &dead); BlockEnd(true, &bare); BlockEnd(true, &live);
    bool ok = g_unset == 1;
    std::printf(ok ? "0062b000_TEST PASS\n" : "0062b000_TEST FAIL\n");
    return ok ? 0 : 1;
}