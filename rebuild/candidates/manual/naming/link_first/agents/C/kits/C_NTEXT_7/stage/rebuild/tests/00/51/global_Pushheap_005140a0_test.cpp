// Behaviour test for 0x005140A0: std::__push_heap of the houses with CIsHouseLargerThan
// Against the step written out below; the comparator is asked with (parent, value).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(long** first, int hole, int top, long* value, long larger);
#pragma comment(linker, "/alternatename:@Function@20=??$__push_heap@PAPAVCThingBuilding@@HPAV1@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@HHPAV1@VCIsHouseLargerThan@@@Z")
static long g_house[17]; static long* g_heap[16]; static long* g_want[16]; static unsigned long g_seed = 1; static long Next(long range) { g_seed = g_seed * 1103515245 + 12345; return (long)((g_seed >> 16) % range); }
extern "C" bool __fastcall Larger(const char* self, void*, const long* parent, const long* value) { CHECK(*self == 0x42 && parent >= g_house && parent < g_house + 16 && value == g_house + 16); return *parent > *value; }
#pragma comment(linker, "/alternatename:??RCIsHouseLargerThan@@QBE_NPBVCThingBuilding@@0@Z=@Larger@16")

int main()
{
    for (int round = 0; round < 40; ++round) for (int hole = 0; hole < 15; ++hole) for (int top = 0; top <= hole; ++top) {
        int i; for (i = 0; i < 16; ++i) g_heap[i] = g_want[i] = &(g_house[i] = Next(9)); long* value = &(g_house[16] = Next(9));
        int at = hole; while (at > top && *g_want[(at - 1) / 2] > *value) { g_want[at] = g_want[(at - 1) / 2]; at = (at - 1) / 2; } g_want[at] = value;      // up to `top`, past every smaller parent
        Function(g_heap, hole, top, value, 0x42); for (i = 0; i < 16; ++i) CHECK(g_heap[i] == g_want[i]);
    }
    printf(g_fails ? "005140a0_TEST FAIL\n" : "005140a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
