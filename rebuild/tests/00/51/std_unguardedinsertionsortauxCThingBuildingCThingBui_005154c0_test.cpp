// Behaviour test for 0x005154C0 __unguarded_insertion_sort_aux of the houses, larger ones first: links the row's object. Each house goes before the smaller ones; the largest stands in front of the range.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ=@Peek@12")
#pragma comment(linker, "/alternatename:@Sort@16=??$__unguarded_insertion_sort_aux@PAPAVCThingBuilding@@PAV1@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@00VCIsHouseLargerThan@@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Definition { void* const* Table; long References; char pad[0x3C]; long LiveSpaces; };                 // CSimBuildingDef: +0x44
class CThingBuilding { public: Definition* Sim; }; class CIsHouseLargerThan { public: unsigned char none; };
static void __fastcall Deleted(Definition*) { WANT(!"a definition is deleted"); }
static void* const g_table[2] = { (void*)Deleted, (void*)Deleted }; static Definition g_definitions[16]; static CThingBuilding g_houses[16]; static int g_asked;
extern "C" void* __fastcall Peek(const CThingBuilding* self, int, Definition** out) { ++g_asked; *out = self->Sim; if (self->Sim) ++self->Sim->References; return out; }
static bool Larger(const CThingBuilding* a, const CThingBuilding* b) { return a->Sim && b->Sim && a->Sim->LiveSpaces > b->Sim->LiveSpaces; }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
static void Houses(int missing)                                    // missing: one of so many houses has no definition (0: none)
{
    for (int i = 0; i < 16; ++i) { g_definitions[i].Table = g_table; g_definitions[i].References = 3; g_definitions[i].LiveSpaces = Random(6) - 1; g_houses[i].Sim = missing && Random(missing) == 0 ? 0 : g_definitions + i; }
}
static void Same() { for (int i = 0; i < 16; ++i) WANT(g_definitions[i].References == 3); }
extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** last, CThingBuilding**, unsigned long compare);
int main()
{
    for (int round = 0; round < 400; ++round) {
        Houses(0); CThingBuilding *list[18], *want[18]; int i, k, start = 1 + Random(3), n = start + Random(13); g_definitions[0].LiveSpaces = 99; for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i;
        for (i = start; i < n; ++i) { CThingBuilding* house = want[i]; for (k = i; Larger(house, want[k - 1]); --k) want[k] = want[k - 1]; want[k] = house; }
        g_asked = 0; Sort(list + start, list + n, 0, 0xCCCCCCCC); WANT(memcmp(list, want, 16 * sizeof list[0]) == 0); WANT(n == start || g_asked >= 4 * (n - start)); Same();
    }
    printf(g_bad ? "005154c0_TEST FAIL\n" : "005154c0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
