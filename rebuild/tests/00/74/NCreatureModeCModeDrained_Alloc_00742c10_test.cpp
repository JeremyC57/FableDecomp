#include <cstdio>
struct Thing { int id; };
static Thing* g_owner = 0;
struct Base { virtual ~Base() {} };
struct Mode : Base { Mode(Thing& t) { g_owner = &t; } char pad[0x7c]; };
static Base* Alloc(Thing& t) { return new Mode(t); }
int main()
{
    Thing t = { 7 };
    Base* b = Alloc(t); if (!b || g_owner != &t || sizeof(Mode) != 0x80) { std::printf("00742c10_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00742c10_TEST PASS\n");
    return 0;
}