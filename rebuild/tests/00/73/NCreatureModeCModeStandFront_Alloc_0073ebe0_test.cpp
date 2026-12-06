#include <cstdio>
struct Thing { int id; };
static Thing* g_owner = 0;
struct Base { virtual ~Base() {} };
struct Mode : Base { Mode(Thing& t) { g_owner = &t; } char pad[0x80]; };
static Base* Alloc(Thing& t) { return new Mode(t); }
int main()
{
    Thing t = { 7 };
    Base* b = Alloc(t); if (!b || g_owner != &t || sizeof(Mode) != 0x84) { std::printf("0073ebe0_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0073ebe0_TEST PASS\n");
    return 0;
}