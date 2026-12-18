// Behaviour test for retail 0x007428E0 NCreatureMode::CModeThunderLightningStorm::Alloc(CThing&) (PLAN7 Q2, 2026-12-18: the factory builds a
// new mode for the incoming thing through the CThing& constructor 0x00740640; the old stand-in read it as a copy of `*this`).
#include <cstdio>
struct Thing { int id; };
static Thing* g_owner = 0;
struct Base { virtual ~Base() {} };
struct Mode : Base { Mode(Thing& t) { g_owner = &t; } char pad[0xc4]; };
static Base* Alloc(Thing& t) { return new Mode(t); }
int main()
{
    Thing t = { 7 };
    Base* b = Alloc(t); if (!b || g_owner != &t || sizeof(Mode) != 0xc8) { std::printf("007428e0_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("007428e0_TEST PASS\n");
    return 0;
}
