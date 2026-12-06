#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
struct D : Base { D() { ++g_ctor; } char pad[0x13c]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x140) { std::printf("0090269c_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0090269c_TEST PASS\n");
    return 0;
}