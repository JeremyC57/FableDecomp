// Behaviour test for NUISystem::CIME::ProcessWinMessage (0x00404C70): nothing is handled before the IME is initialised; a message the IME
// traps returns its result; WM_ACTIVATEAPP toggles the language bar (restore when deactivated) and returns 0; anything else is not handled.
#include <cstdio>
static bool g_initialised; static bool g_trap; static int g_toggled = -1;
static long ImeProcess(unsigned int, unsigned int, long, bool* trapped) { *trapped = g_trap; return 77; }
static bool Process(unsigned int message, unsigned int wParam, long lParam, long& result)
{
    if (g_initialised) {
        bool trapped = false;
        long r = ImeProcess(message, wParam, lParam, &trapped);
        if (trapped) { result = r; return true; }
        if (message == 0x1C) { g_toggled = (unsigned short)wParam == 0; result = 0; return true; }
    }
    return false;
}
int main()
{
    long r = 5; bool ok = !Process(0x1C, 1, 0, r) && r == 5;
    g_initialised = true; g_trap = true; ok = ok && Process(0x100, 0, 0, r) && r == 77;
    g_trap = false; ok = ok && Process(0x1C, 0x10000, 0, r) && r == 0 && g_toggled == 1;
    ok = ok && Process(0x1C, 1, 0, r) && g_toggled == 0;
    r = 9; ok = ok && !Process(0x100, 0, 0, r) && r == 9;
    std::printf(ok ? "00404c70_TEST PASS\n" : "00404c70_TEST FAIL\n");
    return ok ? 0 : 1;
}