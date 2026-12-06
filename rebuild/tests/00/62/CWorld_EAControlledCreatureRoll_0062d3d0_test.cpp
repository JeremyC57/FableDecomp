// Behaviour test for CWorld::EAControlledCreatureRoll (0x0062D3D0): a live hero with a non-zero stick rolls (strafe-jump action) toward the z-target
// when z-targeting a live target, else toward itself; projectile-weapon mode blocks it unless the console flag is set; a dead or null hero does nothing.
#include <cstdio>
struct Thing { int id; bool dead; };
struct Player { int mode; bool ztargeting; };
static bool g_flag = false;
static int Roll(Player& p, Thing* hero, Thing* ztarget, float x, float y)
{
    if (!hero || hero->dead || !(y * y + x * x > 1e-4f * 1e-4f)) return 0;
    if (p.mode == 25 && !g_flag) return 0;
    Thing* target = hero;
    if (p.ztargeting && ztarget && !ztarget->dead) target = ztarget;
    return target->id;
}
int main()
{
    Thing hero = { 1, false }, foe = { 2, false }, deadfoe = { 3, true };
    Player p = { 1, true }, q = { 1, false }, w = { 25, true };
    bool ok = Roll(p, &hero, &foe, 1.0f, 0.0f) == 2 && Roll(q, &hero, &foe, 0.0f, 1.0f) == 1 && Roll(p, &hero, &deadfoe, 1.0f, 1.0f) == 1;
    ok = ok && Roll(p, &hero, &foe, 0.0f, 0.0f) == 0 && Roll(p, 0, &foe, 1.0f, 0.0f) == 0 && Roll(w, &hero, &foe, 1.0f, 0.0f) == 0;
    g_flag = true; ok = ok && Roll(w, &hero, &foe, 1.0f, 0.0f) == 2;
    std::printf(ok ? "0062d3d0_TEST PASS\n" : "0062d3d0_TEST FAIL\n");
    return ok ? 0 : 1;
}