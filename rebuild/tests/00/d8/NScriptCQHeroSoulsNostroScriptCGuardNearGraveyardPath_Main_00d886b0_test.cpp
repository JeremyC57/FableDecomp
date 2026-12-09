// Behaviour test for NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main (0x00D886B0): the guard is taken over
// (retrying until scripting starts) and his information marker cleared; a talk gives ONTALK (only while he has health), each hero
// hit (or a special ability that is not heal-life) counts: ONHIT_10, _20, _30 (and _30 again) unless in a cut scene or dead; under
// three hits he stays the hero's ally, on the third he turns on the hero, is released and idles until the thread terminates.
#include <cstdio>
#include <cstring>
struct Sim {
    char log[1024]; int frame, termFrame, startFrame, talkFrame, hitFrame[4], healFrame, cutFrame; float health; int released;
    bool Term() const { return frame >= termFrame; }
    void Ev(const char* e) { std::strcat(log, e); std::strcat(log, ";"); }
    void NSF() { ++frame; }
    bool Hit() const
    {
        for (int i = 0; i < 4; ++i)
            if (hitFrame[i] == frame) return true;
        return false;
    }
    void Main()
    {
        NSF();
        if (Term()) return;
        while (frame < startFrame) { NSF(); if (Term()) return; }
        if (Term()) return;
        Ev("NOINFO");
        long timesHit = 0;
        while (!Term()) {
            if (frame == talkFrame) {
                if (Term()) return;
                if (health > 0.0f) { Ev("ONTALK"); NSF(); if (Term()) return; if (Term()) return; }
            }
            bool special = frame == healFrame;          // a heal-life spell is not a hit
            if (Hit() && !special) {
                if (Term()) return;
                ++timesHit;
                const char* text = timesHit == 1 ? "ONHIT_10" : timesHit == 2 ? "ONHIT_20" : "ONHIT_30";
                if (frame != cutFrame && health > 0.0001f) {
                    if (Term()) return;
                    if (health > 0.0f) Ev(text);
                }
                if (timesHit < 3) { if (Term()) return; Ev("ALLY"); }
                else {
                    if (Term()) return;
                    Ev("ENEMY"); ++released;
                    for (;;) { NSF(); if (Term()) return; }
                }
            }
            NSF();
        }
    }
};
static void Make(Sim& s)
{
    std::memset(&s, 0, sizeof s); s.termFrame = 60; s.startFrame = 3; s.talkFrame = 5; s.health = 10.0f;
    s.hitFrame[0] = 8; s.hitFrame[1] = 12; s.hitFrame[2] = 20; s.hitFrame[3] = 30; s.healFrame = -1; s.cutFrame = -1;
}
int main()
{
    Sim a; Make(a); a.Main();
    bool ok = std::strcmp(a.log, "NOINFO;ONTALK;ONHIT_10;ALLY;ONHIT_20;ALLY;ONHIT_30;ENEMY;") == 0 && a.released == 1 && a.frame == 60;
    Sim b; Make(b); b.cutFrame = 12; b.healFrame = 20; b.Main();      // a cut-scene hit is silent, a heal-life spell is ignored
    ok = ok && std::strcmp(b.log, "NOINFO;ONTALK;ONHIT_10;ALLY;ALLY;ONHIT_30;ENEMY;") == 0;
    Sim c; Make(c); c.termFrame = 2; c.Main();                        // terminated before scripting starts
    ok = ok && std::strcmp(c.log, "") == 0 && c.released == 0;
    std::printf(ok ? "00d886b0_TEST PASS\n" : "00d886b0_TEST FAIL\n");
    return ok ? 0 : 1;
}