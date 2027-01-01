// Behaviour test for 0x00666B50, CThingCreatureBase::GetAppropriateCombatAnimationFromList: the combat component chooses; without one a random place among the animations that fit the hand, or among all. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// the growth of a vector of four-byte values, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block
extern "C" void __fastcall Grow(Vec* self, void*, int* place, const int* x, const void* tag, unsigned int n, bool end);
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), key[16], i, len = size + (size > n ? size : n); bool end = at == size && Random(2); FreshHeap();
        int* c = size || Random(2) ? (int*)malloc(4 * size + 4 * Random(2)) : 0, other = Random(100000); for (i = 0; i < size; ++i) c[i] = key[i] = Random(100000);
        const int* x = &other; if (size && Random(3) == 0) x = c + Random(size); int k = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); int* d = (int*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 4 * (unsigned)len && (!d || EndIsClean(d)));
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]); free(d); HeapIsEmpty();
    }
}
static int Length(const Vec* v) { return (v->Last - v->First) / 4; }
struct Entry { int Kind; void* Part; }; struct Part { void* Table; int Count, Hand; }; static Part g_parts[12]; static char g_creature[0x140], g_combat[4], g_world[4]; static unsigned long g_seed; static Entry g_map[3]; static int g_answers;
extern "C" const Entry* __fastcall Lower(const Vec* map, void*, const int* kind) { CHECK(map == &At<Vec>(g_creature, 0x44) && *kind == 0x30); const Entry* e = (Entry*)map->First; while (e != (Entry*)map->Last && e->Kind < *kind) ++e; return e; }
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z=@Lower@12")
extern "C" int __fastcall Combat(void* combat, void*, const Vec*) { CHECK(combat == g_combat); ++g_answers; return 4711; }
#pragma comment(linker, "/alternatename:?GetAppropriateCombatAnimationFromList@CTCCombat@@QBEJABV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z=@Combat@12")
class CAnimComponentCombatHandedness; class CAnimationEntry { public: template<class T> void GetComponent(const T** out) const; };      // 0x00669CB0
template<> void CAnimationEntry::GetComponent<CAnimComponentCombatHandedness>(const CAnimComponentCombatHandedness** out) const { *(const Part**)out = &g_parts[*(const int*)this]; }
extern "C" void* __fastcall World(void* thing) { CHECK(thing == g_creature); return g_world; }
#pragma comment(linker, "/alternatename:?PeekWorld@CThing@@IBEABVCWorld@@XZ=@World@4")
extern "C" unsigned long* __fastcall Seed(void* world) { CHECK(world == g_world); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn13@4")
extern "C" int __fastcall Function(const void* self, void*, const Vec* animations);
#pragma comment(linker, "/alternatename:@Function@12=?GetAppropriateCombatAnimationFromList@CThingCreatureBase@@QBEJABV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z")
int main()
{
    for (int turn = 0; turn < 4000; ++turn) {
        int number[12], *list[12], i, n = Random(13), fit = 0, hand = Random(4); memset(g_creature, 0, sizeof g_creature); g_answers = 0; bool combat = Random(8) == 0;
        for (i = 0; i < n; ++i) { number[i] = i; list[i] = &number[i]; g_parts[i].Hand = Random(4); fit += g_parts[i].Hand == hand || hand == 2; } Vec v = { (char*)list, (char*)(list + n), (char*)(list + n) }; At<int>(g_creature, 0x138) = hand;
        g_map[0].Kind = 3; g_map[1].Kind = 0x30; g_map[1].Part = g_combat; g_map[2].Kind = 0x54; At<char*>(g_creature, 0x44) = (char*)g_map; At<char*>(g_creature, 0x48) = (char*)(g_map + 3); if (combat) At<unsigned int>(g_creature, 0x24) = 0x10000;
        unsigned long seed = g_seed = Random(1 << 20) * 977u, count = fit ? fit : n, next = seed * 0x24A1 + 0x24DF; next = Turn13(next); FreshHeap(); int got = Function(g_creature, 0, &v);
        if (combat) CHECK(got == 4711 && g_answers == 1 && g_seed == seed); else if (!n) CHECK(got == -1 && g_seed == seed); else CHECK(got == (int)(next % count) && g_seed == next); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "00666b50_TEST FAIL\n" : "00666b50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
