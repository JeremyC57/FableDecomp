// Links the row's object: CTCAISummon::GetNumberMySummonLimit gives MySummonLimit (+0x38) of the summon definition (+0x0C).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" long __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetNumberMySummonLimit@CTCAISummon@@QBEJXZ")
int main()
{
    static unsigned long self[16], def[20]; int i;
    for (i = 0; i < 16; ++i) self[i] = (unsigned long)self; for (i = 0; i < 20; ++i) def[i] = 0x200 + i;
    self[3] = (unsigned long)def; CHECK(Row(self) == 0x20E); def[14] = (unsigned long)-7; CHECK(Row(self) == -7);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("OK_007fde60\n");
    return 0;
}
