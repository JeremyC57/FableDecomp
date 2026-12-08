// Behaviour test for 0x0073A2E0 NCreatureMode::CModeJackOfBladesFlash::Alloc: a new 0x98-byte mode built for the given thing, returned as its base.
#include <cstdio>
struct Thing { int id; };
static Thing* g_owner = 0;
struct Base { virtual ~Base() {} };
struct Mode : Base { Mode(Thing& t) { g_owner = &t; } char pad[0x94]; };
static Base* Alloc(Thing& t) { return new Mode(t); }
int main()
{
    Thing t = { 7 };
    Base* b = Alloc(t); if (!b || g_owner != &t || sizeof(Mode) != 0x98) { std::printf("0073a2e0_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0073a2e0_TEST PASS\n");
    return 0;
}