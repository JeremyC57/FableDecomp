// Behaviour test for NHitLocationCodelets::HLCStrawDummy (0x008F5D40): no animating component -> nothing; a negated hit wobbles; a melee strike
// spins when a weapon other than the hitter struck, else wobbles; any other hit plays GET_HIT; each play gets a higher priority.
#include <cstdio>
#include <cstring>
struct Anim { char last[16]; long prio; int plays; void PlayAnimation(const char* n, long p, bool) { std::strcpy(last, n); prio = p; plays++; } };
struct Thing { Anim* anim; };
struct Hit { bool negated, melee; Thing* weapon; Thing* hitter; };
static void HLCStrawDummy(Thing& t, const Hit& h)
{
    static long s_hit_animation_priority = 0;
    if (t.anim) {
        const char* a = "GET_HIT";
        if (h.negated) a = "WOBBLE";
        else if (h.melee) a = (h.weapon && h.weapon != h.hitter) ? "GET_HIT_SPIN" : "WOBBLE";
        t.anim->PlayAnimation(a, ++s_hit_animation_priority, false);
    }
}
int main()
{
    Anim an = { "", 0, 0 }; Thing dummy = { &an }, none = { 0 }, sword = { 0 }, hero = { 0 };
    Hit plain = { false, false, 0, &hero }, neg = { true, true, &sword, &hero }, spin = { false, true, &sword, &hero }, fist = { false, true, &hero, &hero };
    HLCStrawDummy(none, plain); bool ok = an.plays == 0;
    HLCStrawDummy(dummy, plain); ok = ok && !std::strcmp(an.last, "GET_HIT") && an.prio == 1;
    HLCStrawDummy(dummy, neg); ok = ok && !std::strcmp(an.last, "WOBBLE") && an.prio == 2;
    HLCStrawDummy(dummy, spin); ok = ok && !std::strcmp(an.last, "GET_HIT_SPIN") && an.prio == 3;
    HLCStrawDummy(dummy, fist); ok = ok && !std::strcmp(an.last, "WOBBLE") && an.prio == 4 && an.plays == 4;
    std::printf(ok ? "008f5d40_TEST PASS\n" : "008f5d40_TEST FAIL\n");
    return ok ? 0 : 1;
}