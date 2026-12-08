// Behaviour test for 0x00D3C840 CQ_GuildTrainingScript::WatchForSparrowKilled: wait for DisplayBirdKilledMessage, show the
// TEXT_QST_028_HERO_KILL_BIRD game info, then wait until it is clicked past.
#include <cstdio>
#include <cstring>
struct Game {
    int frames, clickAt, shownAt; char shown[40];
    Game(int c) : frames(0), clickAt(c), shownAt(-1) { shown[0] = 0; }
    void NewScriptFrame() { ++frames; }
    void DisplayGameInfo(const char* t) { std::strcpy(shown, t); shownAt = frames; }
    bool MsgIsGameInfoClickedPast() { return shownAt >= 0 && frames - shownAt >= clickAt; }
};
struct Script {
    Game* G; bool* flag; int termAfter, checks;
    Script(Game* g, bool* f, int t) : G(g), flag(f), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!*flag) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->DisplayGameInfo("TEXT_QST_028_HERO_KILL_BIRD");
        while (!G->MsgIsGameInfoClickedPast()) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
    }
};
int main()
{
    int fail = 0;
    { bool f = true; Game g(2); Script s(&g, &f, 9); s.Run(); fail |= std::strcmp(g.shown, "TEXT_QST_028_HERO_KILL_BIRD") != 0 || g.frames != 2 || s.checks != 4; }
    { bool f = false; Game g(0); Script s(&g, &f, 3); s.Run(); fail |= g.shown[0] != 0 || g.frames != 4; }
    { bool f = true; Game g(50); Script s(&g, &f, 3); s.Run(); fail |= g.shown[0] == 0 || g.frames != 3; }
    if (fail) { std::printf("00d3c840_TEST FAIL\n"); return 1; }
    std::printf("00d3c840_TEST PASS\n");
    return 0;
}