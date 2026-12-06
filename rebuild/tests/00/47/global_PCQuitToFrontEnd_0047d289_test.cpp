// Behaviour test for 0x0047D289: the world is reset to the front end.
#include <cstdio>
static int g_reset = 0; struct World { void Reset() { ++g_reset; } }; struct Comp { void* pad[9]; World* W; };
static World g_w; static Comp g_c; static Comp* g_p = &g_c;
static void Quit() { g_p->W->Reset(); }
static bool Check() { g_c.W = &g_w; Quit(); return g_reset == 1; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "0047d289_TEST PASS\n" : "0047d289_TEST FAIL\n");
    return ok ? 0 : 1;
}