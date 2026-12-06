// Behaviour test for CWorld::EAControlledCreatureDropObject (0x006296B0): a throw action with the normalised facing vector is set only
// on a live controlled creature.
#include <cstdio>
#include <cmath>
struct Vec { float x, y, z; };
struct Physics { Vec f; Vec GetFacingVector() const { return f; } };
struct Action { Vec force; };
struct Creature { bool dead; int set; Vec got; Physics* ph; void SetCurrentAction(const Action& a) { ++set; got = a.force; } bool IsDead() const { return dead; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EADrop(Player& p)
{
    Creature* s = p.GetPControlledCreature();
    if (s && !s->IsDead()) {
        Vec v = s->ph->GetFacingVector(); float m = 1.0f / std::sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
        Action a = { { v.x * m, v.y * m, v.z * m } }; s->SetCurrentAction(a);
    }
}
int main()
{
    Physics ph = { { 3.0f, 0.0f, 4.0f } };
    Creature c = { false, 0, { 0, 0, 0 }, &ph }; Player p = { &c }; EADrop(p);
    bool ok = c.set == 1 && std::fabs(c.got.x - 0.6f) < 1e-4f && std::fabs(c.got.z - 0.8f) < 1e-4f;
    Creature d = { true, 0, { 0, 0, 0 }, &ph }; Player q = { &d }; EADrop(q); ok = ok && d.set == 0;
    Player n = { 0 }; EADrop(n);
    std::printf(ok ? "006296b0_TEST PASS\n" : "006296b0_TEST FAIL\n");
    return ok ? 0 : 1;
}