// Behaviour test for 0x0077A350, CTCDExperienceOrb::GetExperienceOrbsToCreateForTotalExperience: each orb takes the greatest size below the rest (the smallest size if none is, one at least), the list grows. Runs the row's object.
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
struct Node { bool Black; Node *Parent, *Left, *Right; int Key; float Scale; };
static Node* Build(Node* n, int from, int to, Node* parent) { if (from >= to) return 0; int m = (from + to) / 2; n[m].Parent = parent; n[m].Left = Build(n, from, m, &n[m]); n[m].Right = Build(n, m + 1, to, &n[m]); n[m].Black = true; return &n[m]; }
extern "C" void __fastcall Function(const void* self, void*, int total, Vec* orbs);
#pragma comment(linker, "/alternatename:@Function@16=?GetExperienceOrbsToCreateForTotalExperience@CTCDExperienceOrb@@ABEXJAAV?$vector@JV?$allocator@J@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z")
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        Node n[8], head; char def[0x40], self[0x14]; int size = 1 + Random(7), i, key = Random(4) - 1, model[400], m = 0, total = Random(4) ? Random(300) : Random(7) - 3; if (total > 60 && key + 1 < 2) total = 60; memset(&head, 0, sizeof head);
        for (i = 0; i < size; ++i) { n[i].Key = key; key += 1 + Random(25); } head.Parent = Build(n, 0, size, &head); head.Left = &n[0]; head.Right = &n[size - 1]; At<Node*>(def, 0x2C) = &head; At<int>(def, 0x30) = size; At<void*>(self, 0xC) = def;
        FreshHeap(); Vec v = { 0, 0, 0 }; if (Random(2)) { v.First = (char*)malloc(8); v.Last = v.First + 4; v.End = v.First + 8; At<int>(v.First, 0) = model[m++] = 77; }
        for (int rest = total; rest > 0;) { for (i = 0; i < size && n[i].Key < rest; ++i) { } int orb = n[i ? i - 1 : 0].Key; if (orb < 1) orb = 1; model[m++] = orb; rest -= orb; }
        Function(self, 0, total, &v); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First)); CHECK(Length(&v) != m || !memcmp(model, v.First, 4 * m)); CHECK(g_mallocs == g_frees + (v.First != 0)); free(v.First); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "0077a350_TEST FAIL\n" : "0077a350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
