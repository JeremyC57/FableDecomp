// Behaviour test for 0x00F37030, CGPUScratchBufferTextureManager::FreeMemoryPage: every texture of the page is freed, the page goes to the list of free slots, which grows. Runs the row's object.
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
struct Page { int Resource; Vec Slots; char Rest[0xC]; }; static char g_self[0x44]; static Page g_pages[6]; static int g_freed;
extern "C" void __fastcall FreeEntry(void* self, void*, int index) { CHECK(self == g_self); int q; for (q = 0; q < 6 && !(Length(&g_pages[q].Slots) && At<int>(g_pages[q].Slots.First, 0) == index); ++q) { } CHECK(q < 6); if (q == 6) exit(4); Vec* v = &g_pages[q].Slots; memmove(v->First, v->First + 4, v->Last - v->First - 4); v->Last -= 4; ++g_freed; }
#pragma comment(linker, "/alternatename:?FreeResourceEntry@CGPUScratchBufferTextureManager@@AAEXJ@Z=@FreeEntry@12")
extern "C" void __fastcall Function(void* self, void*, int page);
#pragma comment(linker, "/alternatename:@Function@12=?FreeMemoryPage@CGPUScratchBufferTextureManager@@QAEXJ@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z")
int main()
{
    for (int turn = 0; turn < 300; ++turn) {
        static int slots[6][8]; int model[40], n = 0, next = 1, i; memset(g_self, 0, sizeof g_self); FreshHeap(); At<Vec>(g_self, 0x10).First = (char*)g_pages; At<Vec>(g_self, 0x10).Last = (char*)(g_pages + 6); Vec* v = &At<Vec>(g_self, 0x28);
        for (int k = 0; k < 20; ++k) {
            int count[6]; for (i = 0; i < 6; ++i) { count[i] = Random(8); g_pages[i].Resource = 5; for (int q = 0; q < count[i]; ++q) slots[i][q] = next++; g_pages[i].Slots.First = (char*)slots[i]; g_pages[i].Slots.Last = g_pages[i].Slots.End = (char*)(slots[i] + count[i]); }
            int page = Random(6); g_freed = 0; Function(g_self, 0, page); model[n++] = page; CHECK(g_freed == count[page]); for (i = 0; i < 6; ++i) CHECK(g_pages[i].Resource == (i == page ? -1 : 5) && Length(&g_pages[i].Slots) == (i == page ? 0 : count[i]));
            CHECK(Length(v) == n && SizeOf(v->First) == (unsigned)(v->End - v->First)); if (Length(v) != n) break;
        }
        CHECK(!memcmp(model, v->First, 4 * Length(v))); CHECK(g_mallocs == g_frees + 1); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "00f37030_TEST FAIL\n" : "00f37030_TEST PASS\n");
    return g_fails ? 1 : 0;
}
