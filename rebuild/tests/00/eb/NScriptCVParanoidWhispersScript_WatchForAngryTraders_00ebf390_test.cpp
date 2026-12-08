// Behaviour test for 0x00EBF390 CV_ParanoidWhispersScript::WatchForAngryTraders: a hero hit (plain, or any special ability other than the
// heal-life spell) on either whisperer outside the angry state starts a 20 s anger timer; hits while angry renew it; when it runs out the
// watch stops if exactly one whisperer is alive, otherwise they reposition; both back within 1 m of their start positions -> whistling.
#include <cstdio>
enum { PS_NONE=0, PS_REPOSITION=1, PS_WHISPERING=2, PS_WHISTLING=3, PS_EXPLAINING_ALL=4, PS_ANGRY=5 };
struct Thing { bool alive, hit, anyAbility, healOnly; float dist; };
static bool Hit(const Thing& t) { return t.hit || (t.anyAbility && !t.healOnly); }
struct S { long state; long timer; Thing man, fr; int pauses; bool stopped; };
// One frame of the outer loop; the inner wait counts the timer down (renewed by a hit while angry, once).
static void Frame(S& s, bool hitWhileAngry)
{
    if (s.state != PS_ANGRY && (Hit(s.man) || Hit(s.fr))) { s.timer = 20; s.state = PS_ANGRY; }
    if (s.state == PS_ANGRY) {
        bool renewed = false;
        while (s.timer != 0) { --s.timer; if (hitWhileAngry && !renewed) { s.timer = 20; renewed = true; } }
        if ((s.man.alive && !s.fr.alive) || (!s.man.alive && s.fr.alive)) { s.stopped = true; return; }
        s.state = PS_REPOSITION;
    } else if (s.man.dist > 2.0f || s.fr.dist > 2.0f) s.state = PS_REPOSITION;
    if (s.state == PS_REPOSITION && s.man.dist < 1.0f && s.fr.dist < 1.0f) { ++s.pauses; s.state = PS_WHISTLING; }
}
static S B() { Thing t = { true, false, false, false, 0.5f }; S s = { PS_WHISPERING, 0, t, t, 0, false }; return s; }
int main()
{
    int fail = 0;
    { S s = B(); Frame(s, false); fail |= s.state != PS_WHISPERING || s.pauses != 0; }
    { S s = B(); s.man.hit = true; Frame(s, false); fail |= s.state != PS_WHISTLING || s.pauses != 1 || s.stopped; }
    { S s = B(); s.fr.anyAbility = true; s.fr.healOnly = true; Frame(s, false); fail |= s.state != PS_WHISPERING; }
    { S s = B(); s.fr.anyAbility = true; s.fr.alive = false; Frame(s, true); fail |= !s.stopped || s.state != PS_ANGRY; }
    { S s = B(); s.man.dist = 3.0f; Frame(s, false); fail |= s.state != PS_REPOSITION || s.pauses != 0; }
    { S s = B(); s.state = PS_ANGRY; s.man.hit = true; s.timer = 3; Frame(s, false); fail |= s.timer != 0 || s.state != PS_WHISTLING; }
    if (fail) { std::printf("00ebf390_TEST FAIL\n"); return 1; }
    std::printf("00ebf390_TEST PASS\n");
    return 0;
}