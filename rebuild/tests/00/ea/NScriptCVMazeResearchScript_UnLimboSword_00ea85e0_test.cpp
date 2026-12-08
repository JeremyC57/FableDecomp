// Behaviour test for 0x00EA85E0 CV_MazeResearchScript::UnLimboSword: wait for cs_flags["UNLIMBO"], then (unless the thread is
// terminating) take the sword out of limbo and set its alpha to 0.
#include <cstdio>
struct Game {
    int frames; int flagAt; int limboCalls; bool limbo; float alpha;
    bool* flags;
    Game(int f, bool* m) : frames(0), flagAt(f), limboCalls(0), limbo(true), alpha(1.0f), flags(m) {}
    void NewScriptFrame() { ++frames; if (frames >= flagAt) *flags = true; }
    void EntitySetInLimbo(bool inLimbo, bool) { ++limboCalls; limbo = inLimbo; }
    void EntitySetAlpha(float a, bool) { alpha = a; }
};
struct Script {
    Game* G; bool cs_flags; int termAfter; int checks;
    Script(int t) : G(0), cs_flags(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void UnLimboSword()
    {
        while (!cs_flags) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->EntitySetInLimbo(false, true);
        G->EntitySetAlpha(0.0f, true);
    }
};
int main()
{
    int fail = 0;
    { Script s(5); Game g(0, &s.cs_flags); s.G = &g; s.cs_flags = true; s.UnLimboSword();
      fail |= g.frames != 0 || g.limbo || g.alpha != 0.0f; }
    { Script s(5); Game g(3, &s.cs_flags); s.G = &g; s.UnLimboSword(); fail |= g.frames != 3 || g.limbo || g.alpha != 0.0f; }
    { Script s(2); Game g(10, &s.cs_flags); s.G = &g; s.UnLimboSword(); fail |= g.frames != 3 || g.limboCalls != 0; }
    { Script s(1); Game g(1, &s.cs_flags); s.G = &g; s.UnLimboSword(); fail |= g.frames != 1 || g.limboCalls != 0; }
    if (fail) { std::printf("00ea85e0_TEST FAIL\n"); return 1; }
    std::printf("00ea85e0_TEST PASS\n");
    return 0;
}