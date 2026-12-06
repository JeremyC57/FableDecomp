#include <cstdio>
// Behaviour of WifeGiftWantedIsRunnable: true only for a wife (TCI_WIFE component present) whose WantsNiceGift() is true.
static int g_asked = 0;
static bool wants(bool w) { ++g_asked; return w; }
static bool rule(bool has, bool w) { if (has && wants(w)) return true; return false; }
int main()
{
    if (!(!rule(false, true) && g_asked == 0 && !rule(true, false) && rule(true, true) && g_asked == 2)) { std::printf("00986140_TEST FAIL\n"); return 1; }
    std::printf("00986140_TEST PASS\n");
    return 0;
}