// Links the row's object: CTCUserActionPointBase::IsActionPointFree: is the vector of the free points (+0x0C) not empty.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" bool __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?IsActionPointFree@CTCUserActionPointBase@@QBE_NXZ")
int main()
{
    static unsigned long self[16], points[8]; int i;
    for (i = 0; i < 16; ++i) self[i] = 0x100 + 8 * i;
    for (i = 0; i < 8; ++i) { self[3] = (unsigned long)points; self[4] = (unsigned long)(points + i); CHECK(Row(self) == (i != 0)); }
    self[3] = self[4] = 0; CHECK(!Row(self));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("RB_7febf0_OK\n");
    return 0;
}
