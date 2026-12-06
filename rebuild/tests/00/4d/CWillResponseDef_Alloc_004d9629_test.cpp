#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
#pragma pack(push, 1)
struct D : Base { D() { ++g_ctor; } char pad[0x29]; };
#pragma pack(pop)
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x2d) { std::printf("004d9629_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("004d9629_TEST PASS\n");
    return 0;
}