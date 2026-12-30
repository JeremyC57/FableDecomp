// Links the row's object: CPersistContext_TransferableVector<bool>::Resize(size). A shorter size cuts the vector that +0x4 points to, any other one asks _M_fill_insert (bound here) for the missing number of `false` at its end.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Bools { unsigned char *first, *last, *end; }; struct Transferable { void* Table; Bools* Vector; void* After; };
static int g_fills = 0; static Bools* g_self = 0; static unsigned char* g_place = 0; static unsigned int g_n = 0; static int g_value = 9;
extern "C" void __fastcall FillInsert(Bools* self, int, unsigned char* place, unsigned int n, const unsigned char* value) { ++g_fills; g_self = self; g_place = place; g_n = n; g_value = *value; }
extern "C" void __fastcall Row(Transferable* self, int, long size);
#pragma comment(linker, "/alternatename:@Row@12=?Resize@?$CPersistContext_TransferableVector@_N@@EAEXJ@Z")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z=@FillInsert@20")
int main()
{
    int n, to, i; unsigned char room[16];
    for (n = 0; n <= 6; ++n) for (to = 0; to <= 9; ++to) {
        for (i = 0; i < 16; ++i) room[i] = (unsigned char)(0x40 + i); Bools b = { room, room + n, room + 12 }; Transferable t = { &t, &b, (void*)0x5A5A5A5A }; g_fills = 0; g_value = 9; Row(&t, 0, to);
        if (to < n) CHECK(g_fills == 0 && b.last == room + to); else CHECK(g_fills == 1 && g_self == &b && g_place == room + n && g_n == (unsigned)(to - n) && g_value == 0 && b.last == room + n);
        CHECK(b.first == room && b.end == room + 12 && t.Table == &t && t.Vector == &b && t.After == (void*)0x5A5A5A5A); for (i = 0; i < 16; ++i) CHECK(room[i] == 0x40 + i);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cdd0a0_TEST PASS\n");
    return 0;
}
