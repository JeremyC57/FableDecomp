// Behaviour test for CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition (0x0093AA40): a copy of the row's logic on
// stand-alone types. Nothing happens unless the group is runnable, the creature has a village member component with a village, and
// the village has campfires; then GFRandom(count, seed) picks the campfire (seed * 0x24A1 + 0x24DF, rotated right by 13, modulo the
// count), and the bandit is auto-placed 6 units near it only when that campfire is alive; the placement's result is returned.
#include <stdio.h>
#include <list>
struct Thing { bool dead; float pos; };
static unsigned long Ror13(unsigned long v) { return (v >> 13) | (v << 19); }
static unsigned long GFRandom(unsigned long range, unsigned long* seed)
{
    *seed *= 0x24a1; *seed += 0x24df; *seed = Ror13(*seed);
    return range ? *seed % range : 0;
}
struct Group {
    bool runnable, hasMember, hasVillage; std::list<Thing*> campfires; unsigned long seed;
    float placedPos; float placedDist; int placeCalls; bool placeResult;
    bool AutoPlaceNear(float pos, float dist) { ++placeCalls; placedPos = pos; placedDist = dist; return placeResult; }
    bool InitCreaturePosition()
    {
        if (runnable && hasMember && hasVillage) {
            std::list<Thing*> village_campfires(campfires);
            if (village_campfires.size()) {
                std::list<Thing*>::iterator random_campfire = village_campfires.begin();
                long n = (long)GFRandom((unsigned long)village_campfires.size(), &seed);
                for (long i = 0; i < n; ++i) ++random_campfire;
                if (*random_campfire && !(*random_campfire)->dead)
                    return AutoPlaceNear((*random_campfire)->pos, 6.0f);
            }
        }
        return false;
    }
};

int main()
{
    int fails = 0;
    Thing a = { false, 10.0f }, b = { false, 20.0f }, c = { true, 30.0f };
    Group g; g.runnable = true; g.hasMember = true; g.hasVillage = true; g.seed = 1; g.placeCalls = 0; g.placeResult = true;
    g.campfires.push_back(&a); g.campfires.push_back(&b); g.campfires.push_back(&c);
    unsigned long s = 1; unsigned long pick = GFRandom(3, &s);       // expected index from the same generator
    bool r = g.InitCreaturePosition();
    Thing* expect = pick == 0 ? &a : pick == 1 ? &b : &c;
    if (g.seed != s) ++fails;
    if (expect->dead) { if (r || g.placeCalls != 0) ++fails; }
    else if (!r || g.placeCalls != 1 || g.placedPos != expect->pos || g.placedDist != 6.0f) ++fails;
    // every campfire dead: never placed
    Group d = g; d.campfires.clear(); d.campfires.push_back(&c); d.placeCalls = 0;
    if (d.InitCreaturePosition() || d.placeCalls != 0) ++fails;
    // alive single campfire, placement refused: false passed through
    Group e = g; e.campfires.clear(); e.campfires.push_back(&a); e.placeCalls = 0; e.placeResult = false;
    if (e.InitCreaturePosition() || e.placeCalls != 1 || e.placedPos != 10.0f) ++fails;
    // not runnable / no campfires: nothing
    Group f = g; f.runnable = false; f.placeCalls = 0;
    if (f.InitCreaturePosition() || f.placeCalls != 0) ++fails;
    Group h = g; h.campfires.clear(); h.placeCalls = 0; unsigned long hs = h.seed;
    if (h.InitCreaturePosition() || h.placeCalls != 0 || h.seed != hs) ++fails;
    printf(fails ? "0093aa40_TEST FAIL\n" : "0093aa40_TEST PASS\n");
    return fails ? 1 : 0;
}