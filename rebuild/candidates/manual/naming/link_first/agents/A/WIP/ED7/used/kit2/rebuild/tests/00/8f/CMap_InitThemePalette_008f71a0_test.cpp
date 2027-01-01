// Behaviour test for 0x008F71A0, CMap::InitThemePalette: 256 empty entries, the first one used, whatever the list held; then the stand-in theme is added. Runs the row's object.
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
// the growth of a vector of eight-byte pairs, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block; without memory nothing is written to address 0
struct Pair8 { int Key, Value; }; extern "C" void __fastcall Grow(Vec* self, void*, Pair8* place, const Pair8* x, const void* tag, unsigned int n, bool end);
static Pair8 NewPair() { Pair8 p; p.Key = Random(100000); p.Value = Random(2); return p; } static bool Same(const Pair8& a, const Pair8& b) { return a.Key == b.Key && a.Value == b.Value; }
static int Length(const Vec* v) { return (v->Last - v->First) / 8; }
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, len = size + (size > n ? size : n); Pair8 key[16]; bool end = at == size && Random(2); FreshHeap();
        Pair8 *c = size || Random(2) ? (Pair8*)malloc(8 * size + 8 * Random(2)) : 0, other = NewPair(); for (i = 0; i < size; ++i) c[i] = key[i] = NewPair();
        const Pair8* x = &other; if (size && Random(3) == 0) x = c + Random(size); Pair8 k = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); Pair8* d = (Pair8*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 8 * (unsigned)len && (!d || EndIsClean(d)));
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) CHECK(Same(d[i], key[i])); free(d); HeapIsEmpty();
    }
    Pair8 x = NewPair(); FreshHeap(); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8); HeapIsEmpty();
}
static char g_map[0x1A80]; static int g_added; extern "C" unsigned char __fastcall AddTheme(void* map, void*, unsigned long theme) { CHECK(map == g_map && theme == 0x1234567); ++g_added; return 1; }
#pragma comment(linker, "/alternatename:?AddThemeDefIndexToPalette@CMap@@IAEEK@Z=@AddTheme@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?InitThemePalette@CMap@@IAEXXZ")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@VCThemePaletteEntry@@V?$allocator@VCThemePaletteEntry@@@std@@@std@@IAEXPAVCThemePaletteEntry@@ABV3@ABU__false_type@2@I_N@Z")
int main()
{
    static char manager[0xD8], def[0x54]; At<void*>(manager, 0xD0) = def; At<int>(def, 0x50) = 0x1234567; Vec* v = &At<Vec>(g_map, 0x1A6C); At<void*>(g_map, 0x1C) = manager;
    for (int turn = 0; turn < 60; ++turn) {
        FreshHeap(); int room = turn ? Random(400) : 0, old = Random(room + 1); v->First = room ? (char*)malloc(8 * room) : 0; v->Last = v->First + 8 * old; v->End = v->First + 8 * room; g_added = 0;
        Function(g_map); CHECK(g_added == 1 && Length(v) == 256 && SizeOf(v->First) == (unsigned)(v->End - v->First) && g_mallocs == g_frees + 1); if (Length(v) == 256) for (int i = 0; i < 256; ++i) CHECK(At<int>(v->First, 8 * i) == 0 && At<char>(v->First, 8 * i + 4) == (i == 0)); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "008f71a0_TEST FAIL\n" : "008f71a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
