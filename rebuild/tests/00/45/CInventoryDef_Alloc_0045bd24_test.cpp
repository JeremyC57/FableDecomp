#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
struct D : Base { D() { ++g_ctor; } char pad[0xa30]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0xa34) { std::printf("0045bd24_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0045bd24_TEST PASS\n");
    return 0;
}