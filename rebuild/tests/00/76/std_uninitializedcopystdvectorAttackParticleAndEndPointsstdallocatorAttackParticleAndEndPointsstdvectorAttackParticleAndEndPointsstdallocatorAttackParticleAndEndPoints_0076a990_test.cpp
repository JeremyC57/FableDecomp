// Behaviour test for 0x0076A990, std::__uninitialized_copy over vector<AttackParticleAndEndPoints>: every vector gets a block of its own, every copied particle pointer is counted by its thing. Runs the row's object.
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
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StrCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@4")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
struct Attack { Str Start, End; long Effect, Next; Pointer Particle; };      // 24 bytes
extern "C" Vec* __fastcall Function(Vec* first, Vec* last, Vec* result, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__uninitialized_copy@PAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@PAV12@@std@@YIPAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@0@PAV10@00ABU__false_type@0@@Z")
static void Drop(Attack* a) { StrDtor(&a->Start); StrDtor(&a->End); Destroy(&a->Particle); }
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Attack block[4][5]; int key[4][5], size[4], count[8] = { 0 }, n = Random(5), all = 0, i, k; Vec from[4], to[5]; Fresh(); memset(to, 0x5B, sizeof to); g_strings = 0;
        for (i = 0; i < n; ++i) {
            size[i] = Random(5); all += size[i]; from[i].First = (char*)block[i]; from[i].Last = (char*)(block[i] + size[i]); from[i].End = (char*)(block[i] + 5);
            for (k = 0; k < size[i]; ++k) { Attack* a = &block[i][k]; StrMake(&a->Start, 0, g_text[Random(6)], 0); StrMake(&a->End, 0, g_text[Random(6)], 0); a->Effect = Random(1000); a->Next = Random(1000); key[i][k] = Random(6) - 1; Make(&a->Particle, key[i][k]); if (key[i][k] >= 0) ++count[key[i][k]]; }
        }
        FreshHeap(); CHECK(Function(from, from + n, to, 0) == to + n); CHECK(to[n].First == (char*)0x5B5B5B5B); CHECK(g_strings == 4 * all);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 2 * count[i]);
        for (i = 0; i < n; ++i) {
            Attack* b = (Attack*)to[i].First; CHECK(to[i].Last == (char*)(b + size[i]) && to[i].End == to[i].Last); if (!size[i]) { CHECK(b == 0); continue; }
            CHECK(b != block[i] && SizeOf(b) == size[i] * sizeof(Attack) && EndIsClean(b));
            for (k = 0; k < size[i]; ++k) { Attack* a = &block[i][k]; CHECK(b[k].Start.Text == a->Start.Text && b[k].End.Text == a->End.Text && b[k].Effect == a->Effect && b[k].Next == a->Next && Holds(&b[k].Particle, key[i][k])); }
        }
        for (i = 0; i < n; ++i) for (k = 0; k < size[i]; ++k) Drop(&block[i][k]);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);                  // the copies outlive the source
        for (i = 0; i < n; ++i) { for (k = 0; k < size[i]; ++k) Drop((Attack*)to[i].First + k); free(to[i].First); }
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0); CHECK(g_strings == 0); HeapIsEmpty();
    }
    printf(g_fails ? "0076a990_TEST FAIL\n" : "0076a990_TEST PASS\n");
    return g_fails ? 1 : 0;
}
