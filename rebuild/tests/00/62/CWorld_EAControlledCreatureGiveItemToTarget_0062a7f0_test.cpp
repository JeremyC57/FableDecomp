// Behaviour test for CWorld::EAControlledCreatureGiveItemToTarget (0x0062A7F0): a give action (target, carried item) is set only on a live
// controlled creature whose live target is talkable and in range, and whose primary slot holds an item.
#include <cstdio>
struct Thing { bool dead; int id; bool IsDead() const { return dead; } };
struct Targeting { Thing* t; bool talkable, inrange; Thing* GetPTargetedThing() const { return t; } bool IsTargetedThingOfType(int k) const { return k == 2 && talkable; } bool IsTargetedThingInRange(unsigned long r) const { return r == 2 && inrange; } };
struct Carrying { Thing* item; Thing* GetThingInPrimarySlot() const { return item; } bool IsPrimarySlotFree() const { return item == 0; } };
struct Action { int target, item; };
struct Creature { bool dead; Targeting* tg; Carrying* cr; int target, item;
    bool IsDead() const { return dead; } void SetCurrentAction(const Action& a) { target = a.target; item = a.item; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EAGive(Player& p)
{
    Creature* s = p.GetPControlledCreature();
    if (s && !s->IsDead()) {
        const Targeting* tg = s->tg; Thing* t = tg->GetPTargetedThing();
        if (t && !t->IsDead() && tg->IsTargetedThingOfType(2) && tg->IsTargetedThingInRange(2)) {
            const Carrying* cr = s->cr; Thing* it = cr->GetThingInPrimarySlot();
            if (!cr->IsPrimarySlotFree() && it) { Action a = { t->id, it->id }; s->SetCurrentAction(a); }
        }
    }
}
int main()
{
    Thing tgt = { false, 7 }, item = { false, 9 }, deadt = { true, 5 };
    Targeting tg = { &tgt, true, true }; Carrying cr = { &item }; Carrying empty = { 0 };
    Creature c = { false, &tg, &cr, 0, 0 }; Player p = { &c }; EAGive(p); bool ok = c.target == 7 && c.item == 9;
    Creature e = { false, &tg, &empty, 0, 0 }; Player pe = { &e }; EAGive(pe); ok = ok && e.target == 0;
    Targeting far = { &tgt, true, false }; Creature f = { false, &far, &cr, 0, 0 }; Player pf = { &f }; EAGive(pf); ok = ok && f.target == 0;
    Targeting dt = { &deadt, true, true }; Creature g = { false, &dt, &cr, 0, 0 }; Player pg = { &g }; EAGive(pg); ok = ok && g.target == 0;
    Creature d = { true, &tg, &cr, 0, 0 }; Player q = { &d }; EAGive(q); ok = ok && d.target == 0;
    Player n = { 0 }; EAGive(n);
    std::printf(ok ? "0062a7f0_TEST PASS\n" : "0062a7f0_TEST FAIL\n");
    return ok ? 0 : 1;
}