#include <cstdio>
static int g_ctor = 0;
struct Base { virtual ~Base() {} };
#pragma pack(push, 1)
struct D : Base { D() { ++g_ctor; } char pad[0x36]; };
#pragma pack(pop)
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x3a) { std::printf("00462864_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00462864_TEST PASS\n");
    return 0;
}