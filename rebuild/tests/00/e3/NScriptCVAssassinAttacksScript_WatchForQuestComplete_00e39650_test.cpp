// Behaviour test for 0x00E39650 CV_AssassinAttacksScript::WatchForQuestComplete: wait until every region's kill count reached its max
// (stored in QuestComplete), mark the active quest completed, wait for RewardsGiven, then deactivate V_AssassinAttacks_Activate and
// the active quest.
#include <cstdio>
#include <cstring>
#include <string>
struct Region { long count, max; };
struct Script;
struct Game {
    int frames, rewardAt; Script* s; std::string completed, deact[2]; int nd;
    Game(int r) : frames(0), rewardAt(r), s(0), nd(0) {}
    void NewScriptFrame();
    std::string GetActiveQuestName() { return "V_Active"; }
    void SetQuestAsCompleted(const std::string& q, bool, bool, bool) { completed = q; }
    void DeactivateQuestLater(const std::string& q, long) { deact[nd++ & 1] = q; }
};
struct Script {
    Game* G; Region RegionInfo[5]; bool QuestComplete, RewardsGiven; int termAfter, checks;
    Script(Game* g, int t) : G(g), QuestComplete(false), RewardsGiven(false), termAfter(t), checks(0) { for (int i = 0; i < 5; ++i) { RegionInfo[i].count = 0; RegionInfo[i].max = 2; } }
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        if (IsActiveThreadTerminating()) return;
        while (!(QuestComplete = RegionInfo[3].count >= RegionInfo[3].max && RegionInfo[4].count >= RegionInfo[4].max && RegionInfo[1].count >= RegionInfo[1].max
                              && RegionInfo[2].count >= RegionInfo[2].max && RegionInfo[0].count >= RegionInfo[0].max)) {
            G->NewScriptFrame(); if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        G->SetQuestAsCompleted(G->GetActiveQuestName(), false, false, false);
        while (!RewardsGiven) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->DeactivateQuestLater("V_AssassinAttacks_Activate", 0);
        G->DeactivateQuestLater(G->GetActiveQuestName(), 0);
    }
};
void Game::NewScriptFrame() { ++frames; if (frames <= 5) s->RegionInfo[frames - 1].count = 2; if (frames == rewardAt) s->RewardsGiven = true; }
int main()
{
    int fail = 0;
    { Game g(7); Script s(&g, 30); g.s = &s; s.Run(); fail |= !s.QuestComplete || g.completed != "V_Active" || g.nd != 2 || g.deact[0] != "V_AssassinAttacks_Activate" || g.deact[1] != "V_Active"; }
    { Game g(99); Script s(&g, 4); g.s = &s; s.Run(); fail |= s.QuestComplete || !g.completed.empty(); }
    { Game g(99); Script s(&g, 0); g.s = &s; s.Run(); fail |= g.frames != 0; }
    if (fail) { std::printf("00e39650_TEST FAIL\n"); return 1; }
    std::printf("00e39650_TEST PASS\n");
    return 0;
}