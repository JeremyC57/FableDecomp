// Behaviour test for CQ_HobbeCaveScript::CJames::Main (0x00D95910), the guide-loop frame of the reconstruction: the guide handshake
// (WaitForJamesReleased 1 -> release, 2, wait for 3, script again), the hero-behind test (James nearer the boy than the hero), the far arm
// (hero beyond 9 and behind: stop and call the hero once until he catches up) and the near arm (within 6.5 or not behind: run once;
// between 6.5 and 8 while behind: walk once), and the region-loaded hand-over (follow the hero unless the boy is alive; region following
// is set in both arms).
#include <cstdio>
#include <string>
#include <vector>

struct James {
    bool waiting, running, regionFollowing, followingHero, scripted; long handshake; std::vector<std::string> log;
    James() : waiting(false), running(false), regionFollowing(false), followingHero(true), scripted(true), handshake(0) { }
    void RegionLoaded(bool boyAlive)
    {
        if (boyAlive) { followingHero = false; regionFollowing = true; }
        else { scripted = false; followingHero = true; regionFollowing = true; }
    }
    // one frame of the guide loop; guideFrames = frames the guide needs to answer 3 after James answered 2
    void Frame(float me_to_boy, float hero_to_boy, float me_to_hero, long guideFrames)
    {
        if (handshake == 1) {
            scripted = false; handshake = 2;
            for (long f = 0; handshake != 3; ++f) if (f + 1 >= guideFrames) handshake = 3;
            scripted = true; log.push_back("HANDSHAKE");
        }
        bool heroBehind = me_to_boy < hero_to_boy;
        if (me_to_hero < 9.0f || !heroBehind) {
            if (me_to_hero < 6.5f || !heroBehind) {
                if (!running) { log.push_back("RUN"); running = true; }
            } else if (me_to_hero < 8.0f) {
                if (running) { log.push_back("WALK"); running = false; }
            }
            waiting = false;
        } else {
            log.push_back("CLEAR");
            if (!waiting && heroBehind) { log.push_back("CALL_HERO"); waiting = true; }
        }
    }
};

int main()
{
    bool ok = true;
    James a; a.Frame(5.0f, 3.0f, 2.0f, 1);                                   // hero ahead: run
    ok = ok && a.log.size() == 1 && a.log[0] == "RUN" && a.running && !a.waiting;
    a.Frame(5.0f, 3.0f, 2.0f, 1); ok = ok && a.log.size() == 1;              // already running: nothing new
    a.Frame(3.0f, 10.0f, 7.0f, 1); ok = ok && a.log.back() == "WALK" && !a.running;   // behind, 6.5..8: walk
    a.Frame(3.0f, 10.0f, 8.5f, 1); ok = ok && a.log.size() == 2;            // behind, 8..9: keep pace
    a.Frame(3.0f, 20.0f, 15.0f, 1); ok = ok && a.log.back() == "CALL_HERO" && a.waiting;
    a.Frame(3.0f, 20.0f, 15.0f, 1); ok = ok && a.log.back() == "CLEAR" && a.log.size() == 5;   // called once
    a.Frame(3.0f, 4.0f, 1.0f, 1); ok = ok && !a.waiting && a.log.back() == "RUN";   // hero back: waiting cleared, run again
    James b; b.handshake = 1; b.Frame(5.0f, 3.0f, 2.0f, 4);
    ok = ok && b.handshake == 3 && b.scripted && b.log[0] == "HANDSHAKE" && b.log[1] == "RUN";
    James c; c.RegionLoaded(true); ok = ok && !c.followingHero && c.regionFollowing && c.scripted;
    James d; d.RegionLoaded(false); ok = ok && d.followingHero && d.regionFollowing && !d.scripted;
    std::printf(ok ? "00d95910_TEST PASS\n" : "00d95910_TEST FAIL\n");
    return ok ? 0 : 1;
}
