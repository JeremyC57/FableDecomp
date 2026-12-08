// Behaviour test for 0x00ED13B0 CV_SingingStonesScript::WatchForSpokenToDemonDoors: wait for the master-data flag, then activate
// "V_SingingStones_Activate" unless the thread is terminating.
#include <cstdio>
#include <cstring>
struct Game {
    int frames; int flagAt; char quest[64];
    Game(int f) : frames(0), flagAt(f) { quest[0] = 0; }
    void NewScriptFrame() { ++frames; }
    void ActivateQuest(const char* q) { std::strcpy(quest, q); }
};
struct Script {
    Game* G; int termAfter; int checks;
    Script(Game* g, int t) : G(g), termAfter(t), checks(0) {}
    bool Spoken() const { return G->frames >= G->flagAt; }
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!Spoken()) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        G->ActivateQuest("V_SingingStones_Activate");
    }
};
int main()
{
    int fail = 0;
    { Game g(0); Script s(&g, 5); s.Run(); fail |= g.frames != 0 || std::strcmp(g.quest, "V_SingingStones_Activate") != 0; }
    { Game g(3); Script s(&g, 5); s.Run(); fail |= g.frames != 3 || std::strcmp(g.quest, "V_SingingStones_Activate") != 0; }
    { Game g(10); Script s(&g, 2); s.Run(); fail |= g.frames != 3 || g.quest[0] != 0; }
    { Game g(1); Script s(&g, 1); s.Run(); fail |= g.frames != 1 || g.quest[0] != 0; }
    if (fail) { std::printf("00ed13b0_TEST FAIL\n"); return 1; }
    std::printf("00ed13b0_TEST PASS\n");
    return 0;
}