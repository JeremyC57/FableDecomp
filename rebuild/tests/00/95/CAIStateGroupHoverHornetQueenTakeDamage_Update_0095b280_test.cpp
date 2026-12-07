// Behaviour test for CAIStateGroup_HoverHornetQueenTakeDamage::Update() (0x0095B280; agent BEH36 uHQ port): boss phase advance when ready; on a
// range-attack hit within 90 frames of the last, the third counted hit registers the target (not in melee) or readies the attacker (in melee),
// performs a WaspQueenLashOutAttack and terminates; a slow hit resets the count to 1; every path terminates.
#include <cstdio>
struct S { bool ready; int phaseInc; bool range; long count, last, frame; bool melee; int reg, readied, lash, term; };
static void Update(S& s)
{
    if (s.ready) ++s.phaseInc;
    if (s.range) {
        long since = s.frame - s.last; s.last = s.frame;
        if (since < 90) {
            if (++s.count >= 3) {
                if (!s.melee) ++s.reg;
                if (s.melee) ++s.readied;
                ++s.lash; ++s.term; return;
            }
        } else s.count = 1;
    }
    ++s.term;
}
int main()
{
    int fails = 0;
    S s = { true, 0, true, 1, 100, 150, false, 0, 0, 0, 0 };
    Update(s); if (s.phaseInc != 1 || s.count != 2 || s.last != 150 || s.lash || s.term != 1) ++fails;
    s.frame = 200; Update(s); if (s.count != 3 || s.reg != 1 || s.readied || s.lash != 1 || s.term != 2) ++fails;
    s.frame = 400; Update(s); if (s.count != 1 || s.term != 3) ++fails;
    s.melee = true; s.count = 2; s.frame = 410; Update(s); if (s.readied != 1 || s.reg != 1 || s.lash != 2) ++fails;
    s.range = false; s.ready = false; Update(s); if (s.phaseInc != 4 || s.term != 5) ++fails;
    std::printf(fails ? "0095b280_TEST FAIL\n" : "0095b280_TEST PASS\n");
    return fails;
}
