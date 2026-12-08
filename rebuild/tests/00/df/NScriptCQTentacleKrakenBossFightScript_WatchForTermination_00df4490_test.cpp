// Behaviour test for 0x00DF4490 CQ_TentacleKrakenBossFightScript::WatchForTermination: wait for the mission to fail or succeed, then
// deactivate the active quest later (delay 0) unless the thread is terminating.
#include <cstdio>
#include <cstring>
struct Script;
struct Game {
    int frames; char deactivated[32]; long delay; Script* s;
    Game() : frames(0), delay(-1) { deactivated[0] = 0; }
    void NewScriptFrame();
    const char* GetActiveQuestName() { return "Q_Kraken"; }
    void DeactivateQuestLater(const char* q, long k) { std::strcpy(deactivated, q); delay = k; }
};
struct Script {
    Game* G; bool MissionFailed, MissionSucceeded; int endAt, failAt, termAfter, checks;
    Script(Game* g, int e, bool f, int t) : G(g), MissionFailed(false), MissionSucceeded(false), endAt(e), failAt(f), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!(MissionFailed || MissionSucceeded)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        if (MissionFailed) { if (IsActiveThreadTerminating()) return; } else { if (IsActiveThreadTerminating()) return; }
        G->DeactivateQuestLater(G->GetActiveQuestName(), 0);
    }
};
void Game::NewScriptFrame() { if (++frames >= s->endAt) { if (s->failAt) s->MissionFailed = true; else s->MissionSucceeded = true; } }
int main()
{
    int fail = 0;
    { Game g; Script s(&g, 3, true, 9); g.s = &s; s.Run(); fail |= std::strcmp(g.deactivated, "Q_Kraken") != 0 || g.delay != 0 || g.frames != 3; }
    { Game g; Script s(&g, 1, false, 9); g.s = &s; s.Run(); fail |= std::strcmp(g.deactivated, "Q_Kraken") != 0 || g.delay != 0; }
    { Game g; Script s(&g, 50, false, 4); g.s = &s; s.Run(); fail |= g.deactivated[0] != 0 || g.frames != 5; }
    { Game g; Script s(&g, 1, true, 2); g.s = &s; s.Run(); fail |= g.deactivated[0] != 0; }
    if (fail) { std::printf("00df4490_TEST FAIL\n"); return 1; }
    std::printf("00df4490_TEST PASS\n");
    return 0;
}