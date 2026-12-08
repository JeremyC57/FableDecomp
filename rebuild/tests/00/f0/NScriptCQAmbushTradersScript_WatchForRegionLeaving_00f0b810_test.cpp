// Behaviour test for 0x00F0B810 CQ_AmbushTradersScript::WatchForRegionLeaving: every frame until the thread terminates, while the quest
// has not succeeded, set RegionInvalid when the hero is out of the valid regions and clear it when he is back.
#include <cstdio>
struct Game { int frames; Game() : frames(0) {} void NewScriptFrame() { ++frames; } };
struct Script {
    Game* G; bool QuestSucceeded, RegionInvalid; int dummy; int termAfter, checks;
    Script(Game* g, int t) : G(g), QuestSucceeded(false), RegionInvalid(false), dummy(0), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    bool CheckForValidRegion() { return G->frames != 1 && G->frames != 2; }
    void Run()
    {
        while (!IsActiveThreadTerminating()) {
            if (!QuestSucceeded) {
                if (IsActiveThreadTerminating()) return;
                if (!CheckForValidRegion() && !RegionInvalid) { if (IsActiveThreadTerminating()) return; RegionInvalid = true; }
                else if (CheckForValidRegion() && RegionInvalid) { if (IsActiveThreadTerminating()) return; RegionInvalid = false; }
            }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g; Script s(&g, 5); s.Run(); fail |= !s.RegionInvalid; }      // frame 1 invalid, terminates before the return
    { Game g; Script s(&g, 40); s.Run(); fail |= s.RegionInvalid; }      // back in a valid region by frame 3
    { Game g; Script s(&g, 40); s.QuestSucceeded = true; s.RegionInvalid = true; s.Run(); fail |= !s.RegionInvalid || g.frames != 40; }
    if (fail) { std::printf("00f0b810_TEST FAIL\n"); return 1; }
    std::printf("00f0b810_TEST PASS\n");
    return 0;
}