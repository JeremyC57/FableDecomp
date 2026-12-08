// Behaviour test for 0x00F03330 CQ_AmbushTradersScript::WatchForAllTradersDead: wait until DesertedFarm is loaded, then every frame set
// AllTradersDead while no trader is alive; loops until the thread terminates.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, loadAt; long* alive; int dieAt;
    Game(int l, long* a, int d) : frames(0), loadAt(l), alive(a), dieAt(d) {}
    void NewScriptFrame() { if (++frames == dieAt) *alive = 0; }
    bool IsRegionLoaded(const char* r) { return std::strcmp(r, "DesertedFarm") == 0 && frames >= loadAt; }
};
struct Script {
    Game* G; long TraderAliveCount; bool AllTradersDead; int termAfter, checks;
    Script(int t) : G(0), TraderAliveCount(3), AllTradersDead(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!G->IsRegionLoaded("DesertedFarm")) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        while (!IsActiveThreadTerminating()) {
            if (TraderAliveCount == 0) { if (IsActiveThreadTerminating()) return; AllTradersDead = true; }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Script s(20); Game g(2, &s.TraderAliveCount, 4); s.G = &g; s.Run(); fail |= !s.AllTradersDead; }
    { Script s(20); Game g(2, &s.TraderAliveCount, 99); s.G = &g; s.Run(); fail |= s.AllTradersDead; }
    { Script s(3); Game g(50, &s.TraderAliveCount, 1); s.G = &g; s.Run(); fail |= s.AllTradersDead || g.frames != 4; }
    if (fail) { std::printf("00f03330_TEST FAIL\n"); return 1; }
    std::printf("00f03330_TEST PASS\n");
    return 0;
}