// Behaviour test for CWorld::EAControlledCreatureEndThrowObject (0x006296B0): a throw action with the normalised facing vector scaled by 8 is set only
// on a live controlled creature.
#include <cstdio>
#include <cmath>
struct Vec { float x, y, z; };
struct Physics { Vec f; Vec GetFacingVector() const { return f; } };
struct Action { Vec force; };
struct Creature { bool dead; int set; Vec got; Physics* ph; void SetCurrentAction(const Action& a) { ++set; got = a.force; } bool IsDead() const { return dead; } };
struct Player { Creature* c; Creature* GetPControlledCreature() { return c; } };
static void EAEnd(Player& p)
{
    Creature* s = p.GetPControlledCreature();
    if (s && !s->IsDead()) {
        Vec v = s->ph->GetFacingVector(); float m = 1.0f / std::sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
        Action a = { { v.x * m * 8.0f, v.y * m * 8.0f, v.z * m * 8.0f } }; s->SetCurrentAction(a);
    }
}
int main()
{
    Physics ph = { { 3.0f, 0.0f, 4.0f } };
    Creature c = { false, 0, { 0, 0, 0 }, &ph }; Player p = { &c }; EAEnd(p);
    bool ok = c.set == 1 && std::fabs(c.got.x - 4.8f) < 1e-4f && std::fabs(c.got.z - 6.4f) < 1e-4f;
    Creature d = { true, 0, { 0, 0, 0 }, &ph }; Player q = { &d }; EAEnd(q); ok = ok && d.set == 0;
    Player n = { 0 }; EAEnd(n);
    std::printf(ok ? "006297b0_TEST PASS\n" : "006297b0_TEST FAIL\n");
    return ok ? 0 : 1;
}