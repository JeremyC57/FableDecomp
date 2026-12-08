// Behaviour test for 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction: view-hero mode, a dead or busy creature, or an untalkable /
// out-of-range target stop it; a live game master with a game (hero not in melee, village not hostile) gives the tavern action when the hero
// has money and the "no money" subtitle when not, and nothing else; otherwise a live target gives tutorials and the event byte picks one of
// the five interactions (5 or more: none).
#include <cstdio>
struct S { bool viewHero, dead, busy, firing, talkable, inRange, alive, master, game, melee, crimeEnemy, hasStats; long money;
           bool demonDoor, hasHero; int interaction;
           int tavern, noMoney, action[5], demonTut, interactTut; };
static void Run(S& s)
{
    if (s.viewHero || s.dead) return;
    if (s.busy || s.firing) return;
    if (!s.talkable || !s.inRange) return;
    if (s.alive && s.master && s.game && !s.melee && !s.crimeEnemy) {
        if (s.hasStats) { if (s.money > 0) ++s.tavern; else ++s.noMoney; }
        return;
    }
    if (s.alive && s.hasHero) { if (s.demonDoor) ++s.demonTut; else ++s.interactTut; }
    if (s.interaction >= 0 && s.interaction <= 4) ++s.action[s.interaction];
}
static S B() { S s = { false, false, false, false, true, true, true, false, false, false, false, true, 10, false, true, 1,
                       0, 0, { 0, 0, 0, 0, 0 }, 0, 0 }; return s; }
int main()
{
    int fail = 0;
    { S s = B(); Run(s); fail |= s.action[1] != 1 || s.interactTut != 1 || s.tavern != 0; }
    { S s = B(); s.viewHero = true; Run(s); fail |= s.action[1] != 0 || s.interactTut != 0; }
    { S s = B(); s.busy = true; Run(s); fail |= s.action[1] != 0; }
    { S s = B(); s.inRange = false; Run(s); fail |= s.action[1] != 0; }
    { S s = B(); s.master = s.game = true; Run(s); fail |= s.tavern != 1 || s.action[1] != 0 || s.interactTut != 0; }
    { S s = B(); s.master = s.game = true; s.money = 0; Run(s); fail |= s.noMoney != 1 || s.tavern != 0; }
    { S s = B(); s.master = s.game = true; s.melee = true; Run(s); fail |= s.tavern != 0 || s.action[1] != 1; }
    { S s = B(); s.demonDoor = true; s.interaction = 4; Run(s); fail |= s.demonTut != 1 || s.interactTut != 0 || s.action[4] != 1; }
    { S s = B(); s.alive = false; s.interaction = 0; Run(s); fail |= s.action[0] != 1 || s.interactTut != 0; }
    { S s = B(); s.interaction = 5; Run(s); fail |= s.action[0] + s.action[1] + s.action[2] + s.action[3] + s.action[4] != 0; }
    if (fail) { std::printf("0062a180_TEST FAIL\n"); return 1; }
    std::printf("0062a180_TEST PASS\n");
    return 0;
}
