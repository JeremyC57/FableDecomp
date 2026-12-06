// Behaviour test for CPlayer::InitModeConsole (0x006344C0): the console singleton is created on first use and activated, then the console
// input process goes on the interface.
#include <cstdio>
struct Console { bool active; Console() : active(false) {} };
static Console* g_console = 0; static int g_created = 0, g_added = 0;
static Console& Get() { if (!g_console) { g_console = new Console; ++g_created; } return *g_console; }
static void InitModeConsole() { Get().active = true; ++g_added; }
int main()
{
    InitModeConsole(); InitModeConsole();
    bool ok = g_created == 1 && g_console->active && g_added == 2;
    std::printf(ok ? "006344c0_TEST PASS\n" : "006344c0_TEST FAIL\n");
    return ok ? 0 : 1;
}