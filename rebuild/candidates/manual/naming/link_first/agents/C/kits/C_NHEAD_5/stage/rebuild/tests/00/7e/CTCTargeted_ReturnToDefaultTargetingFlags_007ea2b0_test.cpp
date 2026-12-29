// Links the row's object: CTCTargeted::ReturnToDefaultTargetingFlags. The flags (+0x0C) become those of the definition (+0x14, its +0x28), without a definition 0.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?ReturnToDefaultTargetingFlags@CTCTargeted@@QAEXXZ")
int main()
{
    static unsigned long self[16], def[16]; int i;
    for (i = 0; i < 16; ++i) { self[i] = 0x100 + i; def[i] = 0x200 + i; }
    self[5] = (unsigned long)def; Row(self); CHECK(self[3] == 0x20A);
    self[5] = 0; Row(self); CHECK(self[3] == 0);
    for (i = 0; i < 16; ++i) { CHECK(i == 3 || i == 5 || self[i] == 0x100u + i); CHECK(def[i] == 0x200u + i); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("OK_007ea2b0\n");
    return 0;
}
