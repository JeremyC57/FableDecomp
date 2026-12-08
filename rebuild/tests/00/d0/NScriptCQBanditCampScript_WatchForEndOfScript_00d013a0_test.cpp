// Behaviour test for 0x00D013A0 CQ_BanditCampScript::WatchForEndOfScript: activate Q_BanditCampBossBattle unless BanditCampBoss is
// loaded, yield, wait until the quest is no longer active, then set MissionSucceeded.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, endAt, activated; bool bossLoaded;
    Game(bool b, int e) : frames(0), endAt(e), activated(0), bossLoaded(b) {}
    void NewScriptFrame() { ++frames; }
    bool IsRegionLoaded(const char* r) { return std::strcmp(r, "BanditCampBoss") == 0 && bossLoaded; }
    void ActivateQuest(const char* q) { if (!std::strcmp(q, "Q_BanditCampBossBattle")) ++activated; }
    bool IsQuestActive(const char* q) { return !std::strcmp(q, "Q_BanditCampBossBattle") && frames < endAt; }
};
struct Script {
    Game* G; bool MissionSucceeded; int termAfter, checks;
    Script(Game* g, int t) : G(g), MissionSucceeded(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        if (!G->IsRegionLoaded("BanditCampBoss")) { if (IsActiveThreadTerminating()) return; G->ActivateQuest("Q_BanditCampBossBattle"); }
        G->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        while (!(!G->IsQuestActive("Q_BanditCampBossBattle"))) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        MissionSucceeded = true;
    }
};
int main()
{
    int fail = 0;
    { Game g(false, 3); Script s(&g, 9); s.Run(); fail |= !s.MissionSucceeded || g.activated != 1 || g.frames != 3; }
    { Game g(true, 1); Script s(&g, 9); s.Run(); fail |= !s.MissionSucceeded || g.activated != 0 || g.frames != 1; }
    { Game g(false, 99); Script s(&g, 3); s.Run(); fail |= s.MissionSucceeded; }
    if (fail) { std::printf("00d013a0_TEST FAIL\n"); return 1; }
    std::printf("00d013a0_TEST PASS\n");
    return 0;
}