#include <cstdio>
// Behaviour of WifeClothingIsRunnable: true only for a wife (TCI_WIFE component present) who has noticed an appearance change.
static int g_asked = 0;
static bool noticed(bool n, long& category) { ++g_asked; if (n) category = 3; return n; }
static bool rule(bool has, bool n) { if (has) { long category; if (noticed(n, category)) return true; } return false; }
int main()
{
    if (!(!rule(false, true) && g_asked == 0 && !rule(true, false) && rule(true, true) && g_asked == 2)) { std::printf("00985e90_TEST FAIL\n"); return 1; }
    std::printf("00985e90_TEST PASS\n");
    return 0;
}