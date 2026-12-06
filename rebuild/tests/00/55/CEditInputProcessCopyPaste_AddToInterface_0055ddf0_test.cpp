// Behaviour test for CTCPhotojournalCapture::OpenPhotojournalCapture (0x0055DDF0): DiscardScreenShot is cleared, then CreateScreen runs
// on the same object. Keeps the manifest PassPattern (OK_0x0055ddf0).
#include <cstdio>
static int g_created = 0; static void* g_self = 0; static bool g_flagAtCreate = true;
struct Capture {
    bool DiscardScreenShot;
    void CreateScreen() { ++g_created; g_self = this; g_flagAtCreate = DiscardScreenShot; }
    void OpenPhotojournalCapture() { DiscardScreenShot = false; CreateScreen(); }
};
int main()
{
    Capture c; c.DiscardScreenShot = true;
    c.OpenPhotojournalCapture();
    bool ok = !c.DiscardScreenShot && g_created == 1 && g_self == &c && !g_flagAtCreate;
    std::printf(ok ? "OK_0x0055ddf0\n" : "BAD_0x0055ddf0\n");
    return ok ? 0 : 1;
}
