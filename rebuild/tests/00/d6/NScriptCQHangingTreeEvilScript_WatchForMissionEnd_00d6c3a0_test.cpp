// Behaviour test for 0x00D6C3A0 CQ_HangingTreeEvilScript::WatchForMissionEnd: once the mission timer is at or below zero (and the
// mission has neither succeeded nor had its execution interrupted), yield, pause 1s, set the time-up failure reason and fail the
// mission unless HeroDualArea is loaded.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, expireAt; bool dual; float paused;
    Game(int e, bool d) : frames(0), expireAt(e), dual(d), paused(0) {}
    void NewScriptFrame() { ++frames; }
    long GetTimer() { return frames >= expireAt ? 0 : 5; }
    void Pause(float s) { paused = s; }
    bool IsLevelLoaded(const char* l) { return std::strcmp(l, "HeroDualArea") == 0 && dual; }
};
struct Script {
    Game* G; bool MissionSucceeded, MissionFailed, ExecutionerInterrupted; const char* ReasonForFailing; long CurrentBandits; int termAfter, checks;
    Script(Game* g, int t) : G(g), MissionSucceeded(false), MissionFailed(false), ExecutionerInterrupted(false), ReasonForFailing(""), CurrentBandits(2), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!IsActiveThreadTerminating()) {
            if (CurrentBandits == 0) { if (IsActiveThreadTerminating()) return; }
            if (G->GetTimer() <= 0 && !MissionSucceeded && !ExecutionerInterrupted) {
                if (IsActiveThreadTerminating()) return;
                G->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
                G->Pause(1.0f);
                ReasonForFailing = "TEXT_QST_029_FAILURE_TIME_UP";
                if (!G->IsLevelLoaded("HeroDualArea")) { if (IsActiveThreadTerminating()) return; MissionFailed = true; }
            }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g(2, false); Script s(&g, 12); s.Run(); fail |= !s.MissionFailed || g.paused != 1.0f || std::strcmp(s.ReasonForFailing, "TEXT_QST_029_FAILURE_TIME_UP") != 0; }
    { Game g(2, true); Script s(&g, 12); s.Run(); fail |= s.MissionFailed || g.paused != 1.0f; }
    { Game g(0, false); Script s(&g, 12); s.MissionSucceeded = true; s.Run(); fail |= s.MissionFailed || g.paused != 0; }
    { Game g(99, false); Script s(&g, 5); s.Run(); fail |= s.MissionFailed || g.frames != 5; }
    if (fail) { std::printf("00d6c3a0_TEST FAIL\n"); return 1; }
    std::printf("00d6c3a0_TEST PASS\n");
    return 0;
}