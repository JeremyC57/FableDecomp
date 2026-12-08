// Behaviour test for 0x00D74D30 CQ_HangingTreeGoodScript::MonitorHeroProximity: in state 2, when the hero is over 15 units from the
// prisoner, go to state 4, start a conversation (leader, hero, TEXT_QST_030_GUARD_GET_BACK_HERE), wait until the hero is back under 15
// units or the regions switch, then return to state 2.
#include <cstdio>
#include <cmath>
#include <cstring>
struct Thing { float x; };
static bool Over(const Thing& a, const Thing& b, float d) { return std::fabs(a.x - b.x) > d; }
static bool Under(const Thing& a, const Thing& b, float d) { return std::fabs(a.x - b.x) < d; }
struct Game {
    int frames, convs, people; char line[40]; Thing hero;
    Game() : frames(0), convs(0), people(0) { line[0] = 0; hero.x = 0; }
    void NewScriptFrame() { ++frames; hero.x = (frames >= 2 && frames < 5) ? 30.0f : 0.0f; }
    Thing& GetHero() { return hero; }
    long AddNewConversation(const Thing&, bool, bool) { return ++convs; }
    void AddPersonToConversation(long, const Thing&) { ++people; }
    void AddLineToConversation(long, const char* l, bool, const Thing&, const Thing&) { std::strcpy(line, l); }
};
struct Script {
    Game* G; bool SwitchingRegions; long HTG_State; Thing Leader, Prisoner; int termAfter, checks, maxState;
    Script(Game* g, int t) : G(g), SwitchingRegions(false), HTG_State(2), termAfter(t), checks(0), maxState(2) { Leader.x = 0; Prisoner.x = 0; }
    bool IsActiveThreadTerminating() { if (HTG_State > maxState) maxState = HTG_State; return ++checks > termAfter; }
    void Run()
    {
        while (!IsActiveThreadTerminating()) {
            if (HTG_State == 2 && Over(G->GetHero(), Prisoner, 15.0f)) {
                if (IsActiveThreadTerminating()) return;
                HTG_State = 4;
                long c = G->AddNewConversation(Leader, false, false);
                G->AddPersonToConversation(c, G->GetHero());
                G->AddLineToConversation(c, "TEXT_QST_030_GUARD_GET_BACK_HERE", false, Leader, G->GetHero());
                while (!(Under(G->GetHero(), Prisoner, 15.0f) || SwitchingRegions)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
                if (IsActiveThreadTerminating()) return;
                HTG_State = 2;
            }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g; Script s(&g, 20); s.Run(); fail |= g.convs != 1 || g.people != 1 || std::strcmp(g.line, "TEXT_QST_030_GUARD_GET_BACK_HERE") != 0 || s.HTG_State != 2 || s.maxState != 4; }
    { Game g; Script s(&g, 20); s.HTG_State = 1; s.Run(); fail |= g.convs != 0; }
    if (fail) { std::printf("00d74d30_TEST FAIL\n"); return 1; }
    std::printf("00d74d30_TEST PASS\n");
    return 0;
}