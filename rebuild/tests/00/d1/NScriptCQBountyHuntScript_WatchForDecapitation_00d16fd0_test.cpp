// Behaviour test for 0x00D16FD0 CQ_BountyHuntScript::WatchForDecapitation: wait until the (by-value) target reports MsgIsHitByWithDecapitate("SCRIPT_NAME_HERO") -- a null thing never
// does -- then set the master data's BountyHuntDecapitation unless the thread is terminating.
#include <cstdio>
#include <cstring>
struct Imp { int at; const int* frames; bool Msg(const char* by) const { return std::strcmp(by, "SCRIPT_NAME_HERO") == 0 && *frames >= at; } };
struct Thing { Imp* PImp; bool Msg(const char* by) const { const Imp* imp = PImp; if (!imp) return false; return imp->Msg(by); } };
struct Master { bool flag; };
struct Game { int frames; Game() : frames(0) {} void NewScriptFrame() { ++frames; } };
struct Script {
    Game* G; Master* M; int termAfter, checks;
    Script(Game* g, Master* m, int t) : G(g), M(m), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run(Thing t)
    {
        while (!(t.Msg("SCRIPT_NAME_HERO"))) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        M->flag = true;
    }
};
int main()
{
    int fail = 0;
    { Game g; Master m = { false }; Imp i = { 2, &g.frames }; Thing t = { &i }; Script s(&g, &m, 9); s.Run(t); fail |= !m.flag || g.frames != 2; }
    { Game g; Master m = { false }; Thing t = { 0 }; Script s(&g, &m, 3); s.Run(t); fail |= m.flag || g.frames != 4; }
    { Game g; Master m = { false }; Imp i = { 0, &g.frames }; Thing t = { &i }; Script s(&g, &m, 0); s.Run(t); fail |= m.flag; }
    if (fail) { std::printf("00d16fd0_TEST FAIL\n"); return 1; }
    std::printf("00d16fd0_TEST PASS\n");
    return 0;
}