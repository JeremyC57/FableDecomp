// Behaviour test for 0x0080E4E0, vector<pair<CIntelligentPointer<CThing>, long> >::erase(first, last): the tail moves down through the pair's own assignment, the count of every thing stays the number of pointers to it. Runs the row's object.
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
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
struct Pair { Pointer P; long Value; };
extern "C" Pair* __fastcall PairSet(Pair* to, void*, const Pair* from) { PointerSet(&to->P, 0, PointerGet(&from->P)); to->Value = from->Value; return to; }
#pragma comment(linker, "/alternatename:??4?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@QAEAAU01@ABU01@@Z=@PairSet@12")
extern "C" Pair* __fastcall Function(Vec* self, void*, Pair* first, Pair* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAEPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@PAU32@0@Z")
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int n = Random(9), from = Random(n + 1), to = from + Random(n - from + 1), key[9], value[9], count[8] = { 0 }, i; Pair element[10]; Fresh(); memset(element, 0x5B, sizeof element);
        for (i = 0; i < n; ++i) { key[i] = Random(6) - 1; Make(&element[i].P, key[i]); element[i].Value = value[i] = Random(100000); }
        Vec v = { (char*)element, (char*)(element + n), (char*)(element + 10) };
        CHECK(Function(&v, 0, element + from, element + to) == element + from);
        for (i = to; i < n; ++i) { key[i - (to - from)] = key[i]; value[i - (to - from)] = value[i]; }
        int left = n - (to - from); CHECK(v.First == (char*)element && v.Last == (char*)(element + left) && v.End == (char*)(element + 10));
        for (i = 0; i < left; ++i) { CHECK(Holds(&element[i].P, key[i]) && element[i].Value == value[i]); if (key[i] >= 0) ++count[key[i]]; }
        for (i = left; i < n; ++i) CHECK(element[i].P.Block == DEAD);                   // each vacated pointer is destroyed once
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);
        for (i = 0; i < left; ++i) Destroy(&element[i].P);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0);
    }
    printf(g_fails ? "0080e4e0_TEST FAIL\n" : "0080e4e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
