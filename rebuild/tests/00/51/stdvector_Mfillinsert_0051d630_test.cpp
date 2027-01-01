// Behaviour test for 0x0051D630, vector<CNavigationAreaUpdate::CNavigationLayerUpdate>::_M_fill_insert: layers that move, are written or go into a new block keep lines and blockages of their own, and every line of a blockage that goes is freed. Runs the row's object.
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
struct Line { float F[4]; }; struct Link { Link *Next, *Previous; Line Value; }; struct Blockage { unsigned __int64 Id; Link* List; int Gap; }; struct Layer { Vec Lines, Blockages; };
static void NewList(Blockage* b, unsigned __int64 id, int n, int seed) { b->Id = id; Link* h = b->List = (Link*)malloc(0x18); h->Next = h->Previous = h; for (int i = 0; i < n; ++i) { Link* x = (Link*)malloc(0x18); for (int k = 0; k < 4; ++k) x->Value.F[k] = (float)(seed + i * 4 + k); x->Next = h; x->Previous = h->Previous; h->Previous->Next = x; h->Previous = x; } }
static void Clear(Link* h) { for (Link* x = h->Next; x != h;) { Link* n = x->Next; free(x); x = n; } h->Next = h->Previous = h; }
extern "C" void* __fastcall ListSet(Link** to, void*, Link* const* from) { if (to != from) { Link* h = *to; Clear(h); for (Link* x = (*from)->Next; x != *from; x = x->Next) { Link* n = (Link*)malloc(0x18); n->Value = x->Value; n->Next = h; n->Previous = h->Previous; h->Previous->Next = n; h->Previous = n; } } return to; }
#pragma comment(linker, "/alternatename:??4?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAEAAV01@ABV01@@Z=@ListSet@12")
// a layer made from one number: number % 3 lines, number % 4 blockages with 0 to 2 lines each
static void Make(Layer* l, int k) { int n = k % 3, m = k % 4, i; l->Lines.First = n ? (char*)malloc(16 * n) : 0; l->Lines.Last = l->Lines.End = l->Lines.First + 16 * n; for (i = 0; i < 4 * n; ++i) At<float>(l->Lines.First, 4 * i) = (float)(k + i);
    l->Blockages.First = m ? (char*)malloc(16 * m) : 0; l->Blockages.Last = l->Blockages.End = l->Blockages.First + 16 * m; for (i = 0; i < m; ++i) NewList((Blockage*)l->Blockages.First + i, ((unsigned __int64)k << 32) + i, (k + i) % 3, k + 100 * i); }
static bool Is(const Layer* l, int k) { int n = k % 3, m = k % 4, i; if (l->Lines.Last - l->Lines.First != 16 * n || l->Blockages.Last - l->Blockages.First != 16 * m) return false; for (i = 0; i < 4 * n; ++i) if (At<float>(l->Lines.First, 4 * i) != (float)(k + i)) return false;
    for (i = 0; i < m; ++i) { const Blockage* b = (const Blockage*)l->Blockages.First + i; if (b->Id != ((unsigned __int64)k << 32) + i || SizeOf(b->List) != 0x18) return false; int q = 0; for (Link* x = b->List->Next; x != b->List; x = x->Next, ++q) { if (SizeOf(x) != 0x18 || x->Previous->Next != x) return false; for (int f = 0; f < 4; ++f) if (x->Value.F[f] != (float)(k + 100 * i + q * 4 + f)) return false; } if (q != (k + i) % 3) return false; } return true; }
static void End(Layer* l) { for (Blockage* b = (Blockage*)l->Blockages.First; b != (Blockage*)l->Blockages.Last; ++b) { Clear(b->List); free(b->List); b->List = 0; } free(l->Blockages.First); free(l->Lines.First); l->Blockages.First = l->Blockages.Last = l->Lines.First = 0; }
extern "C" void __fastcall Function(Vec* self, void*, Layer* place, unsigned int n, const Layer* x);
#pragma comment(linker, "/alternatename:@Function@20=?_M_fill_insert@?$vector@VCNavigationLayerUpdate@CNavigationAreaUpdate@@V?$allocator@VCNavigationLayerUpdate@CNavigationAreaUpdate@@@std@@@std@@QAEXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@IABV34@@Z")
int main()
{
    int grown = 0;
    for (int turn = 0; turn < 4000; ++turn) {
        int size = Random(7), room = size + Random(5), at = Random(size + 1), n = Random(5), key[20], i; FreshHeap(); Layer* c = room ? (Layer*)malloc(sizeof(Layer) * room) : 0;
        for (i = 0; i < size; ++i) Make(&c[i], key[i] = Random(1000));
        Layer other; int k = Random(1000); Make(&other, k); const Layer* x = &other; if (size && size + n <= room && Random(3) == 0) { int s = Random(size); x = &c[s]; k = key[s]; }      // the value may be an element
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; int want = n && size + n > room ? size + (size > n ? size : n) : room;
        Function(&v, 0, c + at, n, x); Layer* d = (Layer*)v.First; if (want != room) ++grown;
        for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + want) && (d == c) == (want == room) && SizeOf(d) == want * sizeof(Layer) * (d != 0) && (!d || EndIsClean(d))); CHECK(Is(x == &other ? &other : d + (x - c >= at ? x - c + n : x - c), k));
        for (i = 0; i < size; ++i) { CHECK(Is(&d[i], key[i])); } End(&other);
        for (i = 0; i < size; ++i) { for (int q = i; q < size; ++q) if (q == i || q == i + 1) CHECK(Is(&d[q], key[q])); End(&d[i]); }
        free(d); HeapIsEmpty();
    }
    CHECK(grown > 500);
    printf(g_fails ? "0051d630_TEST FAIL\n" : "0051d630_TEST PASS\n");
    return g_fails ? 1 : 0;
}
