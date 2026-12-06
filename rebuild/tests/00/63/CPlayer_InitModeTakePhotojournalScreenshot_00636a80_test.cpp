// Behaviour test for CPlayer::InitModeTakePhotojournalScreenshot (0x00636A80): close the player GUI (not immediately), open the player
// character's photojournal-capture component, take the main input process off the interface, put the capture process on it -- in order.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Gui { void Close(bool immediately) { g_log[g_n++] = immediately ? 9 : 1; } };
struct Capture { void OpenPhotojournalCapture() { g_log[g_n++] = 2; } };
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } bool AddToInterface() { g_log[g_n++] = 10 + id; return true; } };
struct Player { Gui* gui; Capture* tc; Process main, capture;
    void Init() { gui->Close(false); Capture* c = 0; if (tc) c = tc; c->OpenPhotojournalCapture(); main.RemoveFromInterface(); capture.AddToInterface(); } };
int main()
{
    Gui g; Capture c; Player p; p.gui = &g; p.tc = &c; p.main.id = 3; p.capture.id = 4; p.Init();
    bool ok = g_n == 4 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3 && g_log[3] == 14;
    std::printf(ok ? "00636a80_TEST PASS\n" : "00636a80_TEST FAIL\n");
    return ok ? 0 : 1;
}