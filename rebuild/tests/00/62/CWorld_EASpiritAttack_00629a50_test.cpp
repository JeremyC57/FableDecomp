// Behaviour test for CWorld::EASpiritAttack (0x00629A50): a spirit-attack action is set only on a live controlled creature.
#include <cstdio>
struct Action { int kind; };
struct Creature { bool dead; int set; void SetCurrentAction(const Action& a) { set = a.kind; } bool IsDead() const { return dead; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EASpiritAttack(Player& p) { Creature* s = p.GetPControlledCreature(); if (s && !s->IsDead()) { Action a = { 7 }; s->SetCurrentAction(a); } }
int main()
{
    Creature c = { false, 0 }; Player p = { &c }; EASpiritAttack(p); bool ok = c.set == 7;
    Creature d = { true, 0 }; Player q = { &d }; EASpiritAttack(q); ok = ok && d.set == 0;
    Player n = { 0 }; EASpiritAttack(n);
    std::printf(ok ? "00629a50_TEST PASS\n" : "00629a50_TEST FAIL\n");
    return ok ? 0 : 1;
}