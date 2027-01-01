// Behaviour test for 0x0051ACF0 __partial_sort of the houses, larger ones first: links the row's object. The heap functions are defined here: the smallest house stands first, and a larger one of the rest takes its place. At the end the largest houses stand in front in their order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ=@Peek@12")
#pragma comment(linker, "/alternatename:@Sort@20=??$__partial_sort@PAPAVCThingBuilding@@PAV1@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@000VCIsHouseLargerThan@@@Z")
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
static CThingBuilding **g_first, **g_middle; static int g_made, g_changed, g_sorted;
static void Order(CThingBuilding** first, int n, bool largerFirst) { for (int i = 1; i < n; ++i) for (int k = i; k && (largerFirst ? Larger(first[k], first[k - 1]) : Larger(first[k - 1], first[k])); --k) { CThingBuilding* h = first[k]; first[k] = first[k - 1]; first[k - 1] = h; } }
namespace std {
template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D end, T value, C compare); template<class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C compare, T*, D*);
template<class I, class C> void __fastcall sort_heap(I first, I last, C compare);
template<> void __fastcall __adjust_heap(CThingBuilding** first, int hole, int end, CThingBuilding* value, CIsHouseLargerThan) { ++g_changed; WANT(g_made == 1 && !g_sorted && first == g_first && hole == 0 && end == g_middle - g_first); first[0] = value; Order(first, end, false); }
template<> void __fastcall __make_heap(CThingBuilding** first, CThingBuilding** last, CIsHouseLargerThan, CThingBuilding**, int*) { ++g_made; WANT(first == g_first && last == g_middle && !g_changed); Order(first, (int)(last - first), false); }
template<> void __fastcall sort_heap(CThingBuilding** first, CThingBuilding** last, CIsHouseLargerThan) { ++g_sorted; WANT(first == g_first && last == g_middle); Order(first, (int)(last - first), true); }
}
extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** middle, CThingBuilding** last, CThingBuilding**, unsigned long compare);
int main()
{
    for (int round = 0; round < 600; ++round) {
        Houses(0); CThingBuilding *list[16], *want[16]; int i, n = 2 + Random(14), m = 1 + Random(n); for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i; Order(want, n, true);
        g_first = list; g_middle = list + m; g_made = g_changed = g_sorted = 0; Sort(list, list + m, list + n, 0, 0xCCCCCCCC); WANT(g_made == 1 && g_sorted == 1); Same();
        for (i = 0; i < m; ++i) WANT(list[i]->Sim->LiveSpaces == want[i]->Sim->LiveSpaces);
        unsigned long seen = 0; for (i = 0; i < 16; ++i) { WANT(i < n || list[i] == g_houses + i); seen |= 1ul << (list[i] - g_houses); } WANT(seen == 0xFFFF);
    }
    printf(g_bad ? "0051acf0_TEST FAIL\n" : "0051acf0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
