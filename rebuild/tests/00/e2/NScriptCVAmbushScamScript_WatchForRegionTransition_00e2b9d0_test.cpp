// Behaviour test for 0x00E2B9D0 CV_AmbushScamScript::WatchForRegionTransition: wait for a region-loaded message, then set LeftRegion
// when the loaded region is not Witchwood2 (unless the thread is terminating).
#include <cstdio>
#include <cstring>
struct Game {
    int frames, msgAt; const char* name;
    Game(int m, const char* n) : frames(0), msgAt(m), name(n) {}
    void NewScriptFrame() { ++frames; }
    bool MsgOnRegionLoaded(const char*& out) { if (frames < msgAt) return false; out = name; return true; }
};
struct Script {
    Game* G; bool LeftRegion; int termAfter, checks;
    Script(Game* g, int t) : G(g), LeftRegion(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        const char* region = "";
        while (!G->MsgOnRegionLoaded(region)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        if (std::strcmp(region, "Witchwood2") != 0) { if (IsActiveThreadTerminating()) return; LeftRegion = true; }
    }
};
int main()
{
    int fail = 0;
    { Game g(2, "Oakvale"); Script s(&g, 9); s.Run(); fail |= !s.LeftRegion || g.frames != 2; }
    { Game g(1, "Witchwood2"); Script s(&g, 9); s.Run(); fail |= s.LeftRegion; }
    { Game g(50, "Oakvale"); Script s(&g, 3); s.Run(); fail |= s.LeftRegion || g.frames != 4; }
    { Game g(0, "Oakvale"); Script s(&g, 1); s.Run(); fail |= s.LeftRegion; }
    if (fail) { std::printf("00e2b9d0_TEST FAIL\n"); return 1; }
    std::printf("00e2b9d0_TEST PASS\n");
    return 0;
}