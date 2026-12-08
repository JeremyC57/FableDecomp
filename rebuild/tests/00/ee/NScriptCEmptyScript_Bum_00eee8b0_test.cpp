// Behaviour test for 0x00EEE8B0 CEmptyScript::Bum: each frame, if the bodge flag is set, activate "Bodge_mungery" once and clear it.
#include <cstdio>
#include <cstring>
static bool buttocks;
struct Game {
    int frames, activations; int setAt;
    Game(int s) : frames(0), activations(0), setAt(s) {}
    void NewScriptFrame() { ++frames; if (frames == setAt) buttocks = true; }
    void ActivateQuest(const char* q) { if (std::strcmp(q, "Bodge_mungery") == 0) ++activations; }
};
struct Script {
    Game* G; int termAfter, checks;
    Script(Game* g, int t) : G(g), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Bum()
    {
        while (!IsActiveThreadTerminating()) {
            if (buttocks) {
                if (IsActiveThreadTerminating()) return;
                G->ActivateQuest("Bodge_mungery");
                buttocks = false;
            }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { buttocks = false; Game g(2); Script s(&g, 6); s.Bum(); fail |= g.activations != 1 || buttocks; }
    { buttocks = false; Game g(99); Script s(&g, 3); s.Bum(); fail |= g.activations != 0 || g.frames != 3; }
    { buttocks = true; Game g(99); Script s(&g, 1); s.Bum(); fail |= g.activations != 0 || !buttocks; }
    if (fail) { std::printf("00eee8b0_TEST FAIL\n"); return 1; }
    std::printf("00eee8b0_TEST PASS\n");
    return 0;
}