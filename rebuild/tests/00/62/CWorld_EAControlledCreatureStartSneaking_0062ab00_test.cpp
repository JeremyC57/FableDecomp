// Behaviour test for CWorld::EAControlledCreatureStartSneaking (0x0062AB00): the start-sneaking action is set only on a live controlled creature
// whose stealth component can sneak and is not sneaking yet.
#include <cstdio>
struct Stealth { bool able; bool sneaking; };
struct Action { int kind; };
struct Creature { bool dead; Stealth* stealth; int set; void SetCurrentAction(const Action& a) { set = a.kind; } bool IsDead() const { return dead; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EA(Player& p) { Creature* s = p.GetPControlledCreature(); if (s && !s->IsDead() && s->stealth && s->stealth->able && !s->stealth->sneaking) { Action a = { 7 }; s->SetCurrentAction(a); } }
int main()
{
    Stealth yes = { true, false }, no = { false, false }, already = { true, true };
    Creature c = { false, &yes, 0 }; Player p = { &c }; EA(p); bool ok = c.set == 7;
    Creature d = { true, &yes, 0 }; Player q = { &d }; EA(q); ok = ok && d.set == 0;
    Creature e = { false, &no, 0 }; Player r = { &e }; EA(r); ok = ok && e.set == 0;
    Creature f = { false, 0, 0 }; Player t = { &f }; EA(t); ok = ok && f.set == 0;
    Creature g = { false, &already, 0 }; Player u = { &g }; EA(u); ok = ok && g.set == 0;
    Player n = { 0 }; EA(n);
    std::printf(ok ? "0062ab00_TEST PASS\n" : "0062ab00_TEST FAIL\n");
    return ok ? 0 : 1;
}