// Behaviour test for 0x0051AB90, std::__copy over CRegion: every region that is written keeps lists of its own, a later change of the source reaches none of them. Runs the row's object.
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
// a member container that owns one block: the stand-ins of its copy constructor, assignment and destructor give every container a block of its own, as Fable.exe's do
static int g_owners; static char* const LOST = (char*)0xDEAD0005;
static void Fill(Vec* v, int value) { int n = value % 4; v->First = n ? (char*)malloc(4 * n) : 0; v->Last = v->End = v->First + 4 * n; for (int i = 0; i < n; ++i) At<int>(v->First, 4 * i) = value + i; ++g_owners; }
static int ValueOf(const Vec* v) { int n = (v->Last - v->First) / 4; for (int i = 1; i < n; ++i) CHECK(At<int>(v->First, 4 * i) == At<int>(v->First, 0) + i); return n ? At<int>(v->First, 0) : 0; }
static void Empty(Vec* v) { CHECK(v->First != LOST && v->First != (char*)0x5B5B5B5B); if (v->First) { CHECK(SizeOf(v->First) == (unsigned)(v->Last - v->First)); free(v->First); } v->First = LOST; }
extern "C" void* __fastcall OwnerCopy(Vec* v, void*, const Vec* x) { CHECK(x->First != LOST); Fill(v, ValueOf(x)); return v; }
extern "C" void* __fastcall OwnerSet(Vec* v, void*, const Vec* x) { if (v != x) { int value = ValueOf(x); Empty(v); Fill(v, value); --g_owners; } return v; }
extern "C" void __fastcall OwnerEnd(Vec* v) { Empty(v); --g_owners; }
static int Some() { int v = Random(1000); return v % 4 ? v : 0; }
// CRegion: 0x58 bytes, two lists of maps at +0 and +0xC, a tree at +0x38 (three owners here), a number in between at +0x28
struct Region { Vec Maps, Seen; char Names[0x10]; int Number; char More[0xC]; Vec Exits; char Rest[0x14]; };
static int g_ends; static Region* g_raw;
static void Make(Region* r, int value) { memset(r, 0x5B, sizeof *r); Fill(&r->Maps, value); Fill(&r->Seen, value ? value + 4 : 0); Fill(&r->Exits, value ? value + 8 : 0); r->Number = value; }
static bool Is(const Region* r, int value) { return r->Number == value && ValueOf(&r->Maps) == value && ValueOf(&r->Seen) == (value ? value + 4 : 0) && ValueOf(&r->Exits) == (value ? value + 8 : 0); }
extern "C" void* __fastcall RegionCopy(Region* r, void*, const Region* x) { Make(r, x->Number); return r; }
extern "C" void* __fastcall RegionSet(Region* r, void*, const Region* x) { OwnerSet(&r->Maps, 0, &x->Maps); OwnerSet(&r->Seen, 0, &x->Seen); OwnerSet(&r->Exits, 0, &x->Exits); r->Number = x->Number; return r; }
extern "C" void __fastcall RegionEnd(Region* r) { OwnerEnd(&r->Maps); OwnerEnd(&r->Seen); OwnerEnd(&r->Exits); ++g_ends; }
#pragma comment(linker, "/alternatename:??4CRegion@@QAEAAV0@ABV0@@Z=@RegionSet@12")
static void Change(Region* r) { Vec* v[3] = { &r->Maps, &r->Seen, &r->Exits }; for (int i = 0; i < 3; ++i) if (v[i]->First && v[i]->First != LOST) memset(v[i]->First, 0x22, v[i]->Last - v[i]->First); }
extern "C" Region* __fastcall Function(Region* first, Region* last, Region* result, const void* tag, int*);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PAVCRegion@@PAV1@H@std@@YIPAVCRegion@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Region r[10]; int n = 1 + Random(9), from = Random(n + 1), to = from + Random(n - from + 1), at = Random(from + 1), key[10], i; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) Make(&r[i], key[i] = Some());
        CHECK(Function(r + from, r + to, r + at, 0, 0) == r + at + (to - from)); CHECK(g_owners == 3 * n);
        for (i = from; i < to; ++i) key[at + i - from] = key[i];
        for (i = 0; i < n; ++i) CHECK(Is(&r[i], key[i]));
        for (i = 0; i < n; ++i) { for (int q = i; q < n; ++q) CHECK(Is(&r[q], key[q])); Change(&r[i]); RegionEnd(&r[i]); }      // one goes after the other, the rest stays as it is
        HeapIsEmpty(); CHECK(g_owners == 0);
    }
    printf(g_fails ? "0051ab90_TEST FAIL\n" : "0051ab90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
