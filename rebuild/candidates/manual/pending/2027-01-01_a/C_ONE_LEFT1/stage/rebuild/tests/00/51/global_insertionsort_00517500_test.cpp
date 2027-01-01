// Behaviour test for 0x00517500 __insertion_sort of the houses, larger ones first: links the row's object. A house larger than the first moves the whole sorted part up; any other goes to __unguarded_linear_insert.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ=@Peek@12")
#pragma comment(linker, "/alternatename:@Sort@12=??$__insertion_sort@PAPAVCThingBuilding@@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@0VCIsHouseLargerThan@@@Z")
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
static int g_inserted;
namespace std {
template<class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C compare);
template<> void __fastcall __unguarded_linear_insert(CThingBuilding** last, CThingBuilding* value, CIsHouseLargerThan) { ++g_inserted; WANT(*last == value); while (Larger(value, last[-1])) { last[0] = last[-1]; --last; } *last = value; }
}
extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** last, unsigned long compare);
int main()
{
    for (int round = 0; round < 600; ++round) {
        Houses(round % 3 ? 0 : 5); CThingBuilding *list[16], *want[16]; int i, k, n = Random(14), other = 0; for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i;
        for (i = 1; i < n; ++i) { CThingBuilding* house = want[i]; if (Larger(house, want[0])) k = 0; else { ++other; for (k = i; Larger(house, want[k - 1]); --k) ; } memmove(want + k + 1, want + k, (i - k) * sizeof want[0]); want[k] = house; }
        g_inserted = 0; Sort(list, list + n, 0xCCCCCCCC); WANT(memcmp(list, want, sizeof list) == 0); WANT(g_inserted == other); Same();
    }
    printf(g_bad ? "00517500_TEST FAIL\n" : "00517500_TEST PASS\n");
    return g_bad ? 1 : 0;
}
