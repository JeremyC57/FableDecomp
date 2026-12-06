#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
struct D : Base { D() { ++g_ctor; } char pad[0x60]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x64) { std::printf("004d7f7b_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("004d7f7b_TEST PASS\n");
    return 0;
}