// Behaviour test for 0x00947110, CAIStateGroup_WanderAroundShops::FindPrettyThingInShop: a random one among the living pretty things that the shop owns, 0 if the shop is dead, owns nothing or nothing pretty. Runs the row's object.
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
// CIntelligentPointer: +0 class table, +4 control block (item, count of pointers). The stand-ins below count like 0x00A01B10 .. 0x00A01C10 of Fable.exe.
struct Control { void* Item; int Count; }; struct Pointer { void** Table; Control* Block; };
static Control g_controls[8]; static Control* const DEAD = (Control*)0xDEAD0001;
static void* ItemOf(int k) { return k < 0 ? 0 : &g_controls[k]; }
static void Release(Pointer* p) { CHECK(p->Block != DEAD); if (p->Block && p->Block != DEAD) { CHECK(p->Block->Count > 0); --p->Block->Count; } }
extern "C" void* __fastcall PointerCtor(Pointer* p) { p->Block = 0; return p; }
extern "C" void* __fastcall PointerGet(const Pointer* p) { CHECK(p->Block != DEAD); return p->Block && p->Block != DEAD ? p->Block->Item : 0; }
extern "C" void __fastcall PointerSet(Pointer* p, void*, void* item) { Release(p); p->Block = 0; for (int k = 0; item && k < 8; ++k) if (g_controls[k].Item == item) p->Block = &g_controls[k]; CHECK(!item || p->Block); if (p->Block) ++p->Block->Count; }
extern "C" void __fastcall PointerDtor(Pointer* p) { Release(p); p->Block = DEAD; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PointerGet@4")
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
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
struct Thing { char Head[0x20]; unsigned int Parts[9]; Vec Map; char Rest[0x41]; unsigned char State; char More[6]; }; struct Entry { int Kind; void* Part; }; struct Link { Link *Next, *Previous; Pointer Value; }; static char g_group[4]; static unsigned long g_seed; static int g_seeds;
extern "C" unsigned long* __fastcall Seed(void* group) { CHECK(group == g_group); ++g_seeds; return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn13@4")
extern "C" void* __fastcall Function(void* self, void*, Thing* shop);
#pragma comment(linker, "/alternatename:@Function@12=?FindPrettyThingInShop@CAIStateGroup_WanderAroundShops@@AAEPAVCThing@@PAV2@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@IAEXPAPAVCThing@@ABQAV3@ABU__true_type@2@I_N@Z")
int main()
{
    static Thing shop, things[8]; static Link links[24], head; struct { char Base[12]; Link* List; } owner; Entry map[5]; CHECK(&((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Map == (Vec*)0x44);
    for (int turn = 0; turn < 3000; ++turn) {
        int n = Random(25), i, m = 0, kinds = Random(5); Thing* model[24]; memset(&shop, 0, sizeof shop); memset(things, 0, sizeof things); Fresh(); owner.List = &head; head.Next = head.Previous = &head;
        for (i = 0; i < 5; ++i) { map[i].Kind = i < 2 ? 5 + i : 0x21 + i * 8 - 16; map[i].Part = &owner; if (map[i].Kind != 0x21) map[i].Part = 0; } shop.Map.First = (char*)(map + (kinds < 3 ? kinds : 0)); shop.Map.Last = (char*)(map + 3 + Random(3)); shop.Parts[1] = Random(6) ? 2 : ~2u; shop.State = Random(8) ? 0xFE : 1;
        for (i = 0; i < 8; ++i) { things[i].Parts[2] = Random(3) ? 1u << 20 : ~(1u << 20); things[i].State = Random(3) ? 2 : 3; g_controls[i].Item = &things[i]; }
        for (i = 0; i < n; ++i) { int k = Random(9) - 1; Make(&links[i].Value, k); links[i].Next = &head; links[i].Previous = head.Previous; head.Previous->Next = &links[i]; head.Previous = &links[i]; if (k >= 0 && !(things[k].State & 1) && things[k].Parts[2] & 1u << 20) model[m++] = &things[k]; }
        bool none = Random(20) == 0; if (none || shop.State & 1 || !(shop.Parts[1] & 2)) m = 0; unsigned long seed = g_seed = Random(1 << 20) * 977u, next = Turn13(seed * 0x24A1 + 0x24DF); g_seeds = 0; FreshHeap(); void* got = Function(g_group, 0, none ? 0 : &shop);
        CHECK(got == (m ? model[next % m] : 0) && g_seeds == (m != 0) && g_seed == (m ? next : seed)); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "00947110_TEST FAIL\n" : "00947110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
