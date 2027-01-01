// Behaviour test for 0x008F4990, GetActionAnimSetList: every combination set of the action, or the main set when it plays the action, goes to the end of the caller's list, which grows. Runs the row's object.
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
struct AnimSet { int Mode; Vec Anims; char Rest[0x40]; unsigned char Type; char More[3]; }; struct Entry { int Kind; void* Part; }; static char g_creature[0x50], g_complex[4]; static AnimSet g_main, g_sets[12]; static int g_all; static short g_numbers[12][2], g_main_number; static bool g_combination; static int g_action;
extern "C" bool __fastcall IsCombination(void* thing, void*, int action) { CHECK(thing == g_creature && action == g_action); return g_combination; }
#pragma comment(linker, "/alternatename:?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z=@IsCombination@12")
extern "C" const Entry* __fastcall Lower(const Vec* map, void*, const int* kind) { CHECK(*kind == 0x5A); const Entry* e = (Entry*)map->First; while (e != (Entry*)map->Last && e->Kind < *kind) ++e; return e; }
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z=@Lower@12")
extern "C" void* __fastcall Animator(void* complex) { CHECK(complex == g_complex); return &g_main; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@Animator@4")
extern "C" void __fastcall AllOfType(void* animator, void*, int type, Vec* out) { CHECK(animator == &g_main && type == 1 && !out->First); if (g_all) { out->First = (char*)malloc(4 * g_all); for (int i = 0; i < g_all; ++i) At<void*>(out->First, 4 * i) = &g_sets[i]; } out->Last = out->End = out->First + 4 * g_all; }
#pragma comment(linker, "/alternatename:?GetAllCombinationAnimsFromType@CAnimateThing@@QAEXJAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@@Z=@AllOfType@16")
extern "C" void __cdecl Function(Vec* list, void* creature, int action);        // the row's function is local to its unit; this one only calls it
#pragma comment(linker, "/alternatename:_Function=?GetActionAnimSetList_Use@@YAXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@IAEXPAPAVCAnimSet@@ABQAV3@ABU__true_type@2@I_N@Z")
int main()
{
    CHECK(sizeof(AnimSet) == 0x54); static Entry map[3]; map[0].Kind = 1; map[1].Kind = 0x5A; map[1].Part = g_complex; map[2].Kind = 0x60; At<char*>(g_creature, 0x44) = (char*)map; At<char*>(g_creature, 0x48) = (char*)(map + 3); At<unsigned int>(g_creature, 0x28) = 1u << 26; g_main.Anims.First = (char*)&g_main_number;
    for (int turn = 0; turn < 600; ++turn) {
        Vec v = { 0, 0, 0 }; void* model[80]; int m = 0; FreshHeap();
        for (int k = 0; k < 6; ++k) { g_action = Random(3); g_all = Random(13); g_combination = Random(3) != 0; g_main_number = (short)Random(3); g_main.Type = (unsigned char)Random(3); for (int i = 0; i < g_all; ++i) { g_numbers[i][0] = (short)Random(3); g_sets[i].Anims.First = (char*)g_numbers[i]; if (g_combination && g_numbers[i][0] == g_action) model[m++] = &g_sets[i]; } if (!g_combination && g_main_number == g_action && g_main.Type == 1) model[m++] = &g_main;
            Function(&v, g_creature, g_action); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs - g_frees == (v.First != 0)); if (Length(&v) != m) break; }
        CHECK(Length(&v) != m || !memcmp(model, v.First, 4 * m)); free(v.First); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "008f4990_TEST FAIL\n" : "008f4990_TEST PASS\n");
    return g_fails ? 1 : 0;
}
