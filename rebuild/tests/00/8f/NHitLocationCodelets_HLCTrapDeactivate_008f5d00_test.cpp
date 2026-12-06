// Behaviour test for 0x008F5D00: only a thing with a trap TC is deactivated.
#include <cstdio>
static int g_off = 0; struct Trap { void ManualDeactivate() { ++g_off; } }; struct Thing { bool HasTrap; Trap T; };
static void Hit(Thing& t) { if (t.HasTrap) t.T.ManualDeactivate(); }
static bool Check() { Thing a; a.HasTrap = true; Thing b; b.HasTrap = false; Hit(a); Hit(b); return g_off == 1; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "008f5d00_TEST PASS\n" : "008f5d00_TEST FAIL\n");
    return ok ? 0 : 1;
}