// Behaviour test for 0x00E9C850 CV_IntroductionToTrophiesScript::WatchForQuestComplete: wait until (trophy speech done or attacked) and a
// region-loaded message, then set QuestComplete unless the thread is terminating.
#include <cstdio>
struct Game {
    int frames; int msgAt; int asked;
    Game(int m) : frames(0), msgAt(m), asked(0) {}
    void NewScriptFrame() { ++frames; }
    bool MsgOnRegionLoaded() { ++asked; return frames >= msgAt; }
};
struct Script {
    Game* G; bool trophy, attacked, complete; int termAfter, checks;
    Script(Game* g, bool t, bool a, int term) : G(g), trophy(t), attacked(a), complete(false), termAfter(term), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!((trophy || attacked) && G->MsgOnRegionLoaded())) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        complete = true;
    }
};
int main()
{
    int fail = 0;
    { Game g(2); Script s(&g, true, false, 9); s.Run(); fail |= !s.complete || g.frames != 2; }
    { Game g(0); Script s(&g, false, true, 9); s.Run(); fail |= !s.complete || g.frames != 0; }
    { Game g(0); Script s(&g, false, false, 3); s.Run(); fail |= s.complete || g.frames != 4 || g.asked != 0; }
    { Game g(1); Script s(&g, true, false, 1); s.Run(); fail |= s.complete; }
    if (fail) { std::printf("00e9c850_TEST FAIL\n"); return 1; }
    std::printf("00e9c850_TEST PASS\n");
    return 0;
}