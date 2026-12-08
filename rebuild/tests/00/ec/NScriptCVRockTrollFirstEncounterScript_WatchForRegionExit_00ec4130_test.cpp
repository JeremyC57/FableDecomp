// Behaviour test for 0x00EC4130 WatchForRegionExit: wait until the Witchwood1 region is no longer loaded, then (unless the thread is terminating) SetCreatureGeneratorsEnabled.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, unloadAt, acted;
    Game(int u) : frames(0), unloadAt(u), acted(0) {}
    void NewScriptFrame() { ++frames; }
    bool IsRegionLoaded(const char* r) { return std::strcmp(r, "Witchwood1") == 0 && frames < unloadAt; }
    void Act() { ++acted; }
};
struct Script {
    Game* G; int termAfter, checks;
    Script(Game* g, int t) : G(g), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!(!G->IsRegionLoaded("Witchwood1"))) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->Act();
    }
};
int main()
{
    int fail = 0;
    { Game g(3); Script s(&g, 9); s.Run(); fail |= g.acted != 1 || g.frames != 3; }
    { Game g(0); Script s(&g, 9); s.Run(); fail |= g.acted != 1 || g.frames != 0; }
    { Game g(50); Script s(&g, 2); s.Run(); fail |= g.acted != 0 || g.frames != 3; }
    if (fail) { std::printf("00ec4130_TEST FAIL\n"); return 1; }
    std::printf("00ec4130_TEST PASS\n");
    return 0;
}