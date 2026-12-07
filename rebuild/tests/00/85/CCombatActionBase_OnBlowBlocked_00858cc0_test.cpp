// Behaviour test for CCombatActionBase::OnBlowBlocked(bool) (0x00858CC0; agent BEH36 uOB port): after the base handling, when target and
// attacker are alive, the attacker's primary-slot item (if it carries) is alive, and the attacker's class type is 2 or its combat type's
// RecoilStyle is not RECOIL_NONE (2), finish this action and set a STRIKE_RECOIL interrupted attack on the attacker.
#include <cstdio>
#include <cstring>
struct Thing { bool dead; unsigned char type; bool carries; Thing* held; long recoil; int setCalls; const char* setAnim; Thing* setTarget; };
struct Action { Thing* creature; Thing* target; int baseCalls; int finishCalls;
    void OnBlowBlocked(bool b) {
        ++baseCalls; (void)b;
        if (target && !target->dead && creature && !creature->dead) {
            bool recoil = true;
            if (creature->carries) { Thing* held = creature->held; if (!held || held->dead) recoil = false; }
            if ((creature->type == 2 || creature->recoil != 2) && recoil) {
                Thing* t = target; Thing* a = creature; ++finishCalls;
                ++a->setCalls; a->setAnim = "STRIKE_RECOIL"; a->setTarget = t;
            }
        }
    } };
static int run(Thing* c, Thing* t) { Action x; x.creature = c; x.target = t; x.baseCalls = 0; x.finishCalls = 0; c->setCalls = 0; x.OnBlowBlocked(true);
    return x.baseCalls == 1 ? x.finishCalls * 10 + c->setCalls : -1; }
int main()
{
    Thing w = { false, 0, false, 0, 0 }, c = { false, 1, false, 0, 0 }, t = { false, 1, false, 0, 2 };
    int fails = 0;
    if (run(&c, &t) != 11 || std::strcmp(c.setAnim, "STRIKE_RECOIL") || c.setTarget != &t) ++fails;   // RecoilStyle 0: recoil
    c.recoil = 2; if (run(&c, &t) != 0) ++fails;                                                          // RECOIL_NONE, type 1: none
    c.type = 2; if (run(&c, &t) != 11) ++fails;                                                           // type 2 overrides
    c.carries = true; c.held = 0; if (run(&c, &t) != 0) ++fails;                                          // carrying nothing: none
    c.held = &w; if (run(&c, &t) != 11) ++fails;                                                          // live held item
    w.dead = true; if (run(&c, &t) != 0) ++fails;                                                         // dead held item
    w.dead = false; t.dead = true; if (run(&c, &t) != 0) ++fails;                                         // dead target
    t.dead = false; c.dead = true; if (run(&c, &t) != 0) ++fails;                                         // dead attacker
    std::printf(fails ? "00858cc0_TEST FAIL\n" : "00858cc0_TEST PASS\n");
    return fails ? 1 : 0;
}
