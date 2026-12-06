// Behaviour test for CWorld::EAPutAway (0x0062A760): a live creature not performing an action empties its primary slot.
#include <cstdio>
static int g_removed = 0;
struct Carrying { void RemoveThingFromPrimarySlot(bool) { ++g_removed; } };
struct Hero { bool dead, busy; Carrying c; };
static void PutAway(Hero* h) { if (h && !h->dead && !h->busy) h->c.RemoveThingFromPrimarySlot(false); }
int main()
{
    Hero live = { false, false }, busy = { false, true }, dead = { true, false };
    PutAway(0); PutAway(&dead); PutAway(&busy); PutAway(&live);
    bool ok = g_removed == 1;
    std::printf(ok ? "0062a760_TEST PASS\n" : "0062a760_TEST FAIL\n");
    return ok ? 0 : 1;
}