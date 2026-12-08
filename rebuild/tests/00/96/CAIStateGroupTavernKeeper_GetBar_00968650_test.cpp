// Behaviour test for CAIStateGroup_TavernKeeper::GetBar (0x00968650): a copy of the row's logic on stand-alone types. A dead or
// missing pub, or one without a thing-owner component, gives false and leaves PBar alone; otherwise the live owned things that carry
// the tavern-bar component are collected in order and the first becomes PBar (true); no live bar gives false.
#include <stdio.h>
#include <list>
struct Thing { bool dead; bool isBar; bool hasOwner; std::list<Thing*> owned; };
struct Keeper { Thing* PBar; Thing* PPub; bool GetBar(); };
static bool IsAlive(Thing* t) { return t != 0 && !t->dead; }
bool Keeper::GetBar()
{
    std::list<Thing*> bars;
    if (IsAlive(PPub) && PPub->hasOwner) {
        const std::list<Thing*>& objects = PPub->owned;
        for (std::list<Thing*>::const_iterator it = objects.begin(); it != objects.end(); ++it)
            if (IsAlive(*it) && (*it)->isBar) bars.push_back(*it);
    } else {
        return false;
    }
    if (bars.empty()) return false;
    PBar = bars.front();
    return true;
}
int main()
{
    int fails = 0;
    Thing pub = { false, false, true }, a = { false, false, false }, b = { true, true, false }, c = { false, true, false }, d = { false, true, false };
    Thing sentinel = { false, true, false };
    Keeper k = { &sentinel, 0 };
    if (k.GetBar() || k.PBar != &sentinel) ++fails;                 // no pub
    k.PPub = &pub; pub.dead = true;
    if (k.GetBar() || k.PBar != &sentinel) ++fails;                 // dead pub
    pub.dead = false; pub.hasOwner = false;
    if (k.GetBar() || k.PBar != &sentinel) ++fails;                 // no owner component
    pub.hasOwner = true;
    if (k.GetBar() || k.PBar != &sentinel) ++fails;                 // owns nothing
    pub.owned.push_back(&a); pub.owned.push_back(&b);
    if (k.GetBar() || k.PBar != &sentinel) ++fails;                 // no live bar (a not a bar, b dead)
    pub.owned.push_back(0); pub.owned.push_back(&c); pub.owned.push_back(&d);
    if (!k.GetBar() || k.PBar != &c) ++fails;                       // first live bar wins
    if (fails) { printf("00968650_TEST FAIL %d\n", fails); return 1; }
    printf("00968650_TEST PASS\n");
    return 0;
}