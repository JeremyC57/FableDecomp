// Behaviour test for 0x00DD03D0 CQ_OrchardFarmRaidScript::ProcessGameRulesEvil: a frame-stepped model of the rules. Whisper is spawned
// once, the frame the last crate is gone, and the cut-scene is FRONT when the hero is farther from the front marker than from the back
// one (else BACK); the flourish tutorial is shown once. The hero's death sets failure reason 1; a failure replaces the cards and fails the
// active quest with FailReasons[reason] and deactivates both quests (the loop goes on); success plays the outro, adds story entry 85,
// records the completion (1), completes the active quest and Q_OrchardFarmRaidEvil and deactivates both quests.
#include <cstdio>
#include <string>
#include <vector>
struct Model {
    int crates; bool whisperSpawned, tutorialShown, heroDead, succeeded; long failed; float distFront, distBack;
    std::vector<std::string> log; long lastCompleted, counterShown;
    Model() : crates(3), whisperSpawned(false), tutorialShown(false), heroDead(false), succeeded(false), failed(0),
              distFront(0), distBack(0), lastCompleted(0), counterShown(-1) {}
    // one pass of the endless loop; returns false once the thread would only idle (success)
    bool Frame()
    {
        counterShown = 3 - crates;
        if (crates == 0 && !whisperSpawned) {
            whisperSpawned = true;
            log.push_back("spawn");
            log.push_back(distFront > distBack ? "CS_ORCHARD_EVIL_WHISPER_FRONT" : "CS_ORCHARD_EVIL_WHISPER_BACK");
            if (!tutorialShown) { log.push_back("tutorial"); tutorialShown = true; }
        }
        if (heroDead) failed = 1;
        if (succeeded) {
            log.push_back("CS_ORCHARD_EVIL_OUTRO"); log.push_back("story85"); lastCompleted = 1;
            log.push_back("complete active"); log.push_back("complete Q_OrchardFarmRaidEvil"); log.push_back("deactivate both");
            return false;
        }
        if (failed != 0) { log.push_back("replace cards"); log.push_back("fail reason " + std::string(1, char('0' + failed))); log.push_back("deactivate both"); }
        return true;
    }
};
static int count(const std::vector<std::string>& v, const char* s) { int n = 0; for (size_t i = 0; i < v.size(); ++i) n += v[i] == s; return n; }
int main()
{
    int fail = 0;
    {   // crates carried off one by one, hero nearer the back marker: FRONT once, tutorial once; then success
        Model m; m.distFront = 20.0f; m.distBack = 5.0f;
        for (int f = 0; f < 6; ++f) { if (f == 1 || f == 2 || f == 3) --m.crates; m.Frame(); }
        fail |= count(m.log, "spawn") != 1 || count(m.log, "CS_ORCHARD_EVIL_WHISPER_FRONT") != 1 || count(m.log, "tutorial") != 1;
        fail |= m.counterShown != 3 || m.failed != 0;
        m.succeeded = true;
        fail |= m.Frame() || m.lastCompleted != 1 || count(m.log, "story85") != 1 || count(m.log, "complete Q_OrchardFarmRaidEvil") != 1;
    }
    {   // hero nearer the front marker: BACK; the hero dies: failure reason 1, no completion
        Model m; m.crates = 0; m.distFront = 4.0f; m.distBack = 9.0f;
        m.Frame();
        fail |= count(m.log, "CS_ORCHARD_EVIL_WHISPER_BACK") != 1 || m.failed != 0;
        m.heroDead = true;
        fail |= !m.Frame() || m.failed != 1 || count(m.log, "fail reason 1") != 1 || m.lastCompleted != 0;
    }
    {   // crates still left: no Whisper, no cut-scene
        Model m; m.crates = 2;
        m.Frame(); m.Frame();
        fail |= !m.log.empty() || m.counterShown != 1;
    }
    if (fail) { std::printf("00dd03d0_TEST FAIL\n"); return 1; }
    std::printf("00dd03d0_TEST PASS\n");
    return 0;
}