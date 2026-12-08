// Behaviour test for 0x00EDC5A0 WatchForLeaving: each pass waits for a region-loaded message and looks at whether the region is
// DarkwoodChapel (no state change), then yields a frame; the loop only ends when the thread is terminating.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, msgs, every; const char* names[2];
    Game(int e) : frames(0), msgs(0), every(e) { names[0] = "DarkwoodChapel"; names[1] = "Bowerstone"; }
    void NewScriptFrame() { ++frames; }
    bool MsgOnRegionLoaded(const char*& out) { if (frames % every) return false; out = names[msgs++ & 1]; return true; }
};
struct Script {
    Game* G; int termAfter, checks, compared;
    Script(Game* g, int t) : G(g), termAfter(t), checks(0), compared(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        const char* region = "";
        while (!IsActiveThreadTerminating()) {
            while (!G->MsgOnRegionLoaded(region)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
            if (IsActiveThreadTerminating()) return;
            if (std::strcmp(region, "DarkwoodChapel") != 0) { ++compared; if (IsActiveThreadTerminating()) return; }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g(1); Script s(&g, 7); s.Run(); fail |= g.msgs != 3 || s.compared != 1 || g.frames != 3; }
    { Game g(3); Script s(&g, 0); s.Run(); fail |= g.msgs != 0 || g.frames != 0; }
    if (fail) { std::printf("00edc5a0_TEST FAIL\n"); return 1; }
    std::printf("00edc5a0_TEST PASS\n");
    return 0;
}