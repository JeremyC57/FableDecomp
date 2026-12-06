// Behaviour test for CWorld::EAClosePhotoCapture (0x0062B4D0): unpause, drop the photojournal-screenshot mode (45), close the hero-information
// screens, then destroy the capture screen only when the controlled creature has the photojournal-capture component.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Capture { void DestroyScreen() { g_log[g_n++] = 4; } };
struct Hero { bool has; Capture c; bool GetTC(Capture** out) { if (!has) return false; *out = &c; return true; } };
struct Player { Hero* hero; int removed; void RemoveMode(int m) { removed = m; g_log[g_n++] = 2; } Hero* GetPControlledCreature() { return hero; } };
struct World { bool paused; Player* p;
    void Action() { paused = false; g_log[g_n++] = 1; Player* pl = p; pl->RemoveMode(45); g_log[g_n++] = 3;
        Capture* c; if (pl->GetPControlledCreature()->GetTC(&c)) c->DestroyScreen(); } };
int main()
{
    Hero h; h.has = true; Player p; p.hero = &h; World w; w.paused = true; w.p = &p; w.Action();
    bool ok = g_n == 4 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3 && g_log[3] == 4 && p.removed == 45 && !w.paused;
    h.has = false; g_n = 0; w.Action(); ok = ok && g_n == 3;
    std::printf(ok ? "0062b4d0_TEST PASS\n" : "0062b4d0_TEST FAIL\n");
    return ok ? 0 : 1;
}