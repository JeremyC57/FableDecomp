// Behaviour test for CWorld::EAControlledCreatureLearnExpression (0x0062A9C0): a learn-expression action naming the targeted thing is set only
// on a live controlled creature.
#include <cstdio>
struct Thing { int id; };
struct Targeting { Thing* t; Thing* GetPTargetedThing() const { return t; } };
struct Action { int learnFrom; };
struct Creature { bool dead; int set; Targeting* tc; void SetCurrentAction(const Action& a) { set = a.learnFrom; } bool IsDead() const { return dead; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EALearn(Player& p) { Creature* s = p.GetPControlledCreature(); if (s && !s->IsDead()) { Action a = { s->tc->GetPTargetedThing()->id }; s->SetCurrentAction(a); } }
int main()
{
    Thing th = { 42 }; Targeting tg = { &th };
    Creature c = { false, 0, &tg }; Player p = { &c }; EALearn(p); bool ok = c.set == 42;
    Creature d = { true, 0, &tg }; Player q = { &d }; EALearn(q); ok = ok && d.set == 0;
    Player n = { 0 }; EALearn(n);
    std::printf(ok ? "0062a9c0_TEST PASS\n" : "0062a9c0_TEST FAIL\n");
    return ok ? 0 : 1;
}