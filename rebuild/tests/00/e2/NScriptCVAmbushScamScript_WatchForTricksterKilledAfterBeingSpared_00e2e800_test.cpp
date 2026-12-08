// Behaviour test for 0x00E2E800 CV_AmbushScamScript::WatchForTricksterKilledAfterBeingSpared: wait until the (by-value) trickster reports
// being killed by the hero -- a null thing never is -- then set TricksterKilledAfterBeingSpared unless the thread is terminating.
#include <cstdio>
#include <cstring>
struct Imp { int killedAt; const int* frames; bool MsgIsKilledBy(const char* by) const { return std::strcmp(by, "SCRIPT_NAME_HERO") == 0 && *frames >= killedAt; } };
struct Thing { Imp* PImp; bool MsgIsKilledBy(const char* by) const { if (!PImp) return false; return PImp->MsgIsKilledBy(by); } };
struct Game { int frames; Game() : frames(0) {} void NewScriptFrame() { ++frames; } };
struct Script {
    Game* G; bool Spared; int termAfter, checks;
    Script(Game* g, int t) : G(g), Spared(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run(Thing trickster)
    {
        while (!(trickster.MsgIsKilledBy("SCRIPT_NAME_HERO"))) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        Spared = true;
    }
};
int main()
{
    int fail = 0;
    { Game g; Imp i = { 3, &g.frames }; Thing t = { &i }; Script s(&g, 9); s.Run(t); fail |= !s.Spared || g.frames != 3; }
    { Game g; Thing t = { 0 }; Script s(&g, 4); s.Run(t); fail |= s.Spared || g.frames != 5; }
    { Game g; Imp i = { 0, &g.frames }; Thing t = { &i }; Script s(&g, 0); s.Run(t); fail |= s.Spared || g.frames != 0; }
    if (fail) { std::printf("00e2e800_TEST FAIL\n"); return 1; }
    std::printf("00e2e800_TEST PASS\n");
    return 0;
}