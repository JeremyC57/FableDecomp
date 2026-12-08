// Behaviour test for 0x00DD0F60 CQ_OrchardFarmRaidScript::ProcessGameRulesGood: a frame-stepped model of the rules. The counter shows
// the crates left; no crate left before Whisper came fails with reason 2, the hero's death with reason 1; Whisper is spawned once, after
// the third bandit wave, with the FRONT cut-scene when the hero is farther from the front marker than from the back one (else BACK); the
// flourish tutorial is shown once. Success plays the outro, adds story entry 80, records "no crates were stolen" when none was, records
// the completion (2) and completes Q_OrchardFarmRaidGood.
#include <cstdio>
#include <string>
#include <vector>
struct Model {
    int crates, waves; bool whisperSpawned, tutorialShown, heroDead, succeeded, cratesStolen, noCratesStolen; long failed;
    float distFront, distBack; std::vector<std::string> log; long lastCompleted, counterShown;
    Model() : crates(3), waves(0), whisperSpawned(false), tutorialShown(false), heroDead(false), succeeded(false), cratesStolen(false),
              noCratesStolen(false), failed(0), distFront(0), distBack(0), lastCompleted(0), counterShown(-1) {}
    bool Frame()
    {
        counterShown = crates;
        if (crates == 0 && !whisperSpawned) failed = 2;
        if (heroDead) failed = 1;
        if (waves > 2 && !whisperSpawned) {
            whisperSpawned = true;
            log.push_back("spawn");
            log.push_back(distFront > distBack ? "CS_ORCHARD_GOOD_WHISPER_FRONT" : "CS_ORCHARD_GOOD_WHISPER_BACK");
            if (!tutorialShown) { log.push_back("tutorial"); tutorialShown = true; }
        }
        if (heroDead) failed = 1;
        if (succeeded) {
            log.push_back("CS_ORCHARD_GOOD_OUTRO"); log.push_back("story80");
            if (!cratesStolen) noCratesStolen = true;
            lastCompleted = 2; log.push_back("complete Q_OrchardFarmRaidGood");
            return false;
        }
        if (failed != 0) log.push_back("fail reason " + std::string(1, char('0' + failed)));
        return true;
    }
};
static int count(const std::vector<std::string>& v, const char* s) { int n = 0; for (size_t i = 0; i < v.size(); ++i) n += v[i] == s; return n; }
int main()
{
    int fail = 0;
    {   // three waves, hero nearer the back marker: FRONT once, tutorial once; success with no crate stolen
        Model m; m.distFront = 20.0f; m.distBack = 5.0f;
        for (int f = 0; f < 5; ++f) { if (f < 3) ++m.waves; m.Frame(); }
        fail |= count(m.log, "spawn") != 1 || count(m.log, "CS_ORCHARD_GOOD_WHISPER_FRONT") != 1 || count(m.log, "tutorial") != 1;
        fail |= m.counterShown != 3 || m.failed != 0;
        m.succeeded = true;
        fail |= m.Frame() || m.lastCompleted != 2 || !m.noCratesStolen || count(m.log, "story80") != 1;
    }
    {   // all crates gone before Whisper: reason 2; then the hero dies: reason 1
        Model m; m.crates = 0;
        m.Frame();
        fail |= m.failed != 2 || count(m.log, "fail reason 2") != 1;
        m.heroDead = true; m.Frame();
        fail |= m.failed != 1;
    }
    {   // hero nearer the front marker: BACK; crates stolen: no "no crates stolen" record
        Model m; m.waves = 3; m.distFront = 4.0f; m.distBack = 9.0f; m.cratesStolen = true;
        m.Frame(); m.succeeded = true; m.Frame();
        fail |= count(m.log, "CS_ORCHARD_GOOD_WHISPER_BACK") != 1 || m.noCratesStolen;
    }
    if (fail) { std::printf("00dd0f60_TEST FAIL\n"); return 1; }
    std::printf("00dd0f60_TEST PASS\n");
    return 0;
}