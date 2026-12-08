// Behaviour test for 0x00E50210 CV_BeardyBaldyScript::WatchForNewBeard: wait for the phase gate, then on every hair-type-changed message for area
// 128 set AcquiredNewBeard (and, for the moustache, AllHairChanged); loops until the thread terminates.
#include <cstdio>
struct Game {
    int frames, msgEvery, asked; int lastArea;
    Game(int e) : frames(0), msgEvery(e), asked(0), lastArea(-1) {}
    void NewScriptFrame() { ++frames; }
    bool MsgOnHeroHairTypeChanged(int area) { ++asked; lastArea = area; return frames % msgEvery == 0; }
};
struct Script {
    Game* G; bool gate, other, acquired, all; int termAfter, checks, sets;
    Script(Game* g, bool ga, bool o, int t) : G(g), gate(ga), other(o), acquired(false), all(false), termAfter(t), checks(0), sets(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!(1 == 0 ? gate : (gate || other))) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        while (!IsActiveThreadTerminating()) {
            while (!G->MsgOnHeroHairTypeChanged(128)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
            if (IsActiveThreadTerminating()) return;
            acquired = true; ++sets; if (1 == 2) all = true;
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g(2); Script s(&g, true, false, 9); s.Run(); fail |= !s.acquired || g.lastArea != 128 || s.sets < 2 || ((1 == 2) && !s.all); }
    { Game g(1); Script s(&g, false, false, 3); s.Run(); fail |= s.acquired || g.asked != 0 || g.frames != 4; }
    { Game g(1); Script s(&g, false, true, 4); s.Run(); fail |= (1 == 0) ? s.acquired : !s.acquired; }
    if (fail) { std::printf("00e50210_TEST FAIL\n"); return 1; }
    std::printf("00e50210_TEST PASS\n");
    return 0;
}