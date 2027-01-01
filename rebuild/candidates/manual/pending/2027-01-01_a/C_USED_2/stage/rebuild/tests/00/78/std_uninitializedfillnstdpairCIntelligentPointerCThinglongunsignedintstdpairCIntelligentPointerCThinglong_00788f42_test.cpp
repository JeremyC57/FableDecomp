// Behaviour test for 0x00788F42, std::__uninitialized_fill_n over pair<CIntelligentPointer<CThing>, long>: every copy is a pointer of its own that the thing counts. Runs the row's object.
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
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PointerGet@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PointerSet@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
struct Pair { Pointer P; long Value; };
extern "C" Pair* __fastcall Function(Pair* first, unsigned int n, const Pair* value, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__uninitialized_fill_n@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@IU12@@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@IABU10@ABU__false_type@0@@Z")
int main()
{
    for (int turn = 0; turn < 400; ++turn) {
        int n = turn < 8 ? turn : Random(12), k = Random(5) - 1, i; Pair value, copy[16]; memset(copy, 0x5B, sizeof copy); Fresh(); Make(&value.P, k); value.Value = Random(100000);
        CHECK(Function(copy, n, &value, 0) == copy + n); CHECK(k < 0 || g_controls[k].Count == n + 1); CHECK(*(int*)&copy[n] == 0x5B5B5B5B);
        for (i = 0; i < n; ++i) CHECK(Holds(&copy[i].P, k) && copy[i].Value == value.Value);
        Destroy(&value.P); CHECK(k < 0 || g_controls[k].Count == n);
        for (i = 0; i < n; ++i) { Destroy(&copy[i].P); CHECK(k < 0 || g_controls[k].Count == n - 1 - i); }
    }
    printf(g_fails ? "00788f42_TEST FAIL\n" : "00788f42_TEST PASS\n");
    return g_fails ? 1 : 0;
}
