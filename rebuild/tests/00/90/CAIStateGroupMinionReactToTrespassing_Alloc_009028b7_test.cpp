#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
struct D : Base { D() { ++g_ctor; } char pad[0x1c]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x20) { std::printf("009028b7_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("009028b7_TEST PASS\n");
    return 0;
}