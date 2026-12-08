// Behaviour test for 0x0062BB70 CWorld::EAControlledCreatureUnsheatheRangedWeapon: view-hero mode and the ability mutex stop it; a
// projectile weapon in the primary slot sheathes; otherwise a weapon-allowed hero with a live ranged weapon unsheathes it.
#include <cstdio>
struct S { bool viewHero, mutex, heroAlive, hasCarrying, slotAlive, slotProjectile, hasHero, weaponsAllowed, rangedAlive; int sheathe, unsheathe; };
static void Run(S& s)
{
    if (s.viewHero) return;
    if (s.heroAlive && s.mutex) return;
    if (s.heroAlive) {
        if (s.hasCarrying && s.slotAlive && s.slotProjectile) { ++s.sheathe; return; }
        if (s.hasHero && s.weaponsAllowed && s.rangedAlive) ++s.unsheathe;
    }
}
static S B() { S s = { false, false, true, true, false, false, true, true, true, 0, 0 }; return s; }
int main()
{
    int fail = 0;
    { S s = B(); Run(s); fail |= s.unsheathe != 1 || s.sheathe != 0; }
    { S s = B(); s.viewHero = true; Run(s); fail |= s.unsheathe != 0; }
    { S s = B(); s.mutex = true; Run(s); fail |= s.unsheathe != 0; }
    { S s = B(); s.slotAlive = s.slotProjectile = true; Run(s); fail |= s.sheathe != 1 || s.unsheathe != 0; }
    { S s = B(); s.weaponsAllowed = false; Run(s); fail |= s.unsheathe != 0; }
    { S s = B(); s.rangedAlive = false; Run(s); fail |= s.unsheathe != 0; }
    if (fail) { std::printf("0062bb70_TEST FAIL\n"); return 1; }
    std::printf("0062bb70_TEST PASS\n");
    return 0;
}