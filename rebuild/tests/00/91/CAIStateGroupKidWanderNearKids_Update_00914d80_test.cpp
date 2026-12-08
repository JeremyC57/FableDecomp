// Behaviour test for CAIStateGroup_KidWanderNearKids::Update (0x00914D80): a copy of the row's logic on stand-alone types. Each pass
// finds the nearest other child (not the creature itself, category child); none -> Terminate and stop. If a wander position near that
// child exists, walk there (repeat-until-finished, walking); a walk that does not finish -> Terminate and stop. Then idle: not finished
// -> stop (no Terminate). Then do nothing: in progress -> next pass, else stop.
#include <stdio.h>
#include <vector>
enum { NULL_R = 0, TERMINATE = 1, FINISHED = 2, FAILED = 3, IN_PROGRESS = 4 };
struct Thing { float x; int type; };   // type 1 = child
struct Kid {
    Thing* self; std::vector<Thing*> things;
    int terminates, moves, idles, waits; float lastTarget;
    std::vector<int> moveResults, idleResults, waitResults; bool wanderOk;
    int Pop(std::vector<int>& v, int def) { if (v.empty()) return def; int r = v.front(); v.erase(v.begin()); return r; }
    bool GetPBestThing(Thing** out)
    {
        Thing* best = 0;
        for (size_t i = 0; i < things.size(); ++i) {
            Thing* t = things[i];
            if (t != self && t->type == 1) {
                if (!best) best = t;
                else { float db = best->x - self->x, dt = t->x - self->x; if (dt * dt < db * db) best = t; }
            }
        }
        *out = best; return best != 0;
    }
    void Update()
    {
        do {
            Thing* pother_child;
            if (!GetPBestThing(&pother_child)) { ++terminates; return; }
            if (wanderOk) {
                lastTarget = pother_child->x; ++moves;
                if (Pop(moveResults, FINISHED) != FINISHED) { ++terminates; return; }
            }
            ++idles;
            if (Pop(idleResults, FINISHED) != FINISHED) return;
            ++waits;
        } while (Pop(waitResults, FAILED) == IN_PROGRESS);
    }
};
static Kid Make(Thing* self, Thing* a, Thing* b) { Kid k; k.self = self; k.things.push_back(self); if (a) k.things.push_back(a); if (b) k.things.push_back(b);
    k.terminates = k.moves = k.idles = k.waits = 0; k.lastTarget = 0; k.wanderOk = true; return k; }
int main()
{
    int fails = 0;
    Thing me = { 0, 1 }, near = { 2, 1 }, far = { -5, 1 }, adult = { 1, 2 };
    Kid k = Make(&me, &far, &near); k.waitResults.push_back(IN_PROGRESS); k.waitResults.push_back(FAILED);
    k.Update();   // two passes, nearest child each time
    if (k.terminates != 0 || k.moves != 2 || k.idles != 2 || k.waits != 2 || k.lastTarget != 2) ++fails;
    Kid n = Make(&me, &adult, 0); n.Update();   // no other child: terminate at once
    if (n.terminates != 1 || n.moves != 0 || n.idles != 0) ++fails;
    Kid m = Make(&me, &near, 0); m.moveResults.push_back(FAILED); m.Update();   // the walk fails: terminate
    if (m.terminates != 1 || m.moves != 1 || m.idles != 0) ++fails;
    Kid i = Make(&me, &near, 0); i.wanderOk = false; i.idleResults.push_back(FAILED); i.Update();   // no wander pos, idle not finished: stop
    if (i.terminates != 0 || i.moves != 0 || i.idles != 1 || i.waits != 0) ++fails;
    if (fails) { printf("00914d80_TEST FAIL %d\n", fails); return 1; }
    printf("00914d80_TEST PASS\n");
    return 0;
}