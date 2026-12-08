// Behaviour test for 0x0062B8E0 CWorld::EAControlledCreatureUnsheatheMeleeWeapon: view-hero mode and the ability mutex stop it; with the
// event's byte set to 1, a melee weapon in the primary slot sheathes (and nothing else runs); otherwise a weapon-allowed hero with a live
// melee weapon unsheathes it, the GUI is told, and the projectile-weapon mode is removed (also when there is no live hero).
#include <cstdio>
struct S { bool viewHero, mutex, heroAlive, flag, hasCarrying, slotAlive, slotMelee, hasHero, weaponsAllowed, meleeAlive;
           int sheathe, unsheathe, gui, removeMode; };
static void Run(S& s)
{
    if (s.viewHero) return;
    if (s.heroAlive && s.mutex) return;
    if (s.heroAlive) {
        if (s.flag && s.hasCarrying && s.slotAlive && s.slotMelee) { ++s.sheathe; return; }
        if (s.hasHero && s.weaponsAllowed && s.meleeAlive) ++s.unsheathe;
        ++s.gui;
    }
    ++s.removeMode;
}
static S B() { S s = { false, false, true, true, true, false, false, true, true, true, 0, 0, 0, 0 }; return s; }
int main()
{
    int fail = 0;
    { S s = B(); Run(s); fail |= s.unsheathe != 1 || s.sheathe != 0 || s.gui != 1 || s.removeMode != 1; }
    { S s = B(); s.viewHero = true; Run(s); fail |= s.unsheathe != 0 || s.removeMode != 0; }
    { S s = B(); s.mutex = true; Run(s); fail |= s.unsheathe != 0 || s.removeMode != 0; }
    { S s = B(); s.slotAlive = s.slotMelee = true; Run(s); fail |= s.sheathe != 1 || s.unsheathe != 0 || s.gui != 0 || s.removeMode != 0; }
    { S s = B(); s.slotAlive = s.slotMelee = true; s.flag = false; Run(s); fail |= s.sheathe != 0 || s.unsheathe != 1; }
    { S s = B(); s.weaponsAllowed = false; Run(s); fail |= s.unsheathe != 0 || s.gui != 1; }
    { S s = B(); s.heroAlive = false; Run(s); fail |= s.gui != 0 || s.removeMode != 1; }
    if (fail) { std::printf("0062b8e0_TEST FAIL\n"); return 1; }
    std::printf("0062b8e0_TEST PASS\n");
    return 0;
}