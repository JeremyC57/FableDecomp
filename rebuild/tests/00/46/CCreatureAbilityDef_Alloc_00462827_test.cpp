#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };

struct D : Base { D() { ++g_ctor; } char pad[0x3c]; };

static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x40) { std::printf("00462827_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00462827_TEST PASS\n");
    return 0;
}