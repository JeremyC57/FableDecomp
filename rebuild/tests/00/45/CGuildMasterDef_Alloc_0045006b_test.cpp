#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };

struct D : Base { D() { ++g_ctor; } char pad[0x2c]; };

static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x30) { std::printf("0045006b_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0045006b_TEST PASS\n");
    return 0;
}