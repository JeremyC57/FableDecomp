// Behaviour test for 0x004FB260: true and SetAsMoving(true) when the thing has physics.
#include <cstdio>
static int g_moving = 0; struct Phys { void SetAsMoving(bool b) { g_moving += b; } }; struct Thing { Phys* P; };
static bool SetAsMoving(Thing& t) { Phys* p = t.P; if (p) { p->SetAsMoving(true); return true; } return false; }
static bool Check() { Phys p; Thing a = { &p }, b = { 0 }; return SetAsMoving(a) && !SetAsMoving(b) && g_moving == 1; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "004fb260_TEST PASS\n" : "004fb260_TEST FAIL\n");
    return ok ? 0 : 1;
}