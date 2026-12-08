// Behaviour test for 0x00F0BA50 CQ_AmbushTradersScript::IntroPart2Checker: wait until CSFlagMap["ConvoyTrigger1"] is true (looking it up
// inserts it), then activate Q_AmbushTraders_ActivatePhase2 unless the thread is terminating.
#include <cstdio>
#include <map>
#include <string>
struct Game {
    int frames, setAt; std::map<std::string, bool>* flags; std::string activated;
    Game(int s) : frames(0), setAt(s), flags(0) {}
    void NewScriptFrame() { if (++frames == setAt) (*flags)["ConvoyTrigger1"] = true; }
    void ActivateQuest(const std::string& q) { activated = q; }
};
struct Script {
    Game* G; std::map<std::string, bool> CSFlagMap; int termAfter, checks;
    Script(Game* g, int t) : G(g), termAfter(t), checks(0) { g->flags = &CSFlagMap; }
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!(CSFlagMap["ConvoyTrigger1"] == true)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->ActivateQuest("Q_AmbushTraders_ActivatePhase2");
    }
};
int main()
{
    int fail = 0;
    { Game g(3); Script s(&g, 9); s.Run(); fail |= g.activated != "Q_AmbushTraders_ActivatePhase2" || g.frames != 3; }
    { Game g(99); Script s(&g, 2); s.Run(); fail |= !g.activated.empty() || g.frames != 3 || s.CSFlagMap.count("ConvoyTrigger1") != 1; }
    { Game g(1); Script s(&g, 1); s.Run(); fail |= !g.activated.empty(); }
    if (fail) { std::printf("00f0ba50_TEST FAIL\n"); return 1; }
    std::printf("00f0ba50_TEST PASS\n");
    return 0;
}