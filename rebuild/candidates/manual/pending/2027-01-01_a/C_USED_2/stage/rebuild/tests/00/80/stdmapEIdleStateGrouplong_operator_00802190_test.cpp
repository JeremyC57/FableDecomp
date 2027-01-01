// Behaviour test for 0x00802190, map<EIdleStateGroup, long>::operator[]: the number of the key, a new node with 0 in its place if there is none; insert_unique with any place to try first finds the same place. Runs the row's object.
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
// STLport 4.6 tree: node {red / black, parent, left, right, value at +0x10}, tree {header, count}. The stand-in of _Rebalance only colours: the order is what counts here.
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; }; struct Tree { Node* Header; unsigned int Count; int Compare; };
static int g_rebalanced; extern "C" void __cdecl Rebalance(Node* x, Node*& root) { ++g_rebalanced; x->Black = false; root->Black = true; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static Node* NextOf(Node* x) { if (x->Right) { x = x->Right; while (x->Left) x = x->Left; return x; } Node* y = x->Parent; while (x == y->Right) { x = y; y = y->Parent; } return x->Right != y ? y : x; }
static void EmptyTree(Tree* t, Node* header) { memset(header, 0, 0x10); header->Left = header->Right = header; t->Header = header; t->Count = 0; t->Compare = 0x77; }
// map<K, V>::operator[] over four-byte keys and values, and the tree's insert_unique with a place to try first
typedef Node* const* Place; static int KeyOf(const Node* n) { return At<int>(n, 0x10); } static bool Less(int a, int b); static int g_want;
extern "C" int* __fastcall Function(Tree* self, void*, const int* key); extern "C" Node** __fastcall InsertAt(Tree* self, void*, Node** result, Node* place, const int* pair);
static void CheckTree(const Tree* t, const int* keys, int n)        // in order, ends and parents right, every node a block of its own
{
    CHECK((int)t->Count == n && t->Compare == 0x77); int q = 0; const Node* h = t->Header; if (!n) { CHECK(!h->Parent && h->Left == h && h->Right == h); return; } CHECK(h->Parent && h->Parent->Parent == h);
    for (Node* x = h->Left; x != h && q < 60; x = NextOf(x), ++q) { CHECK(SizeOf(x) == 0x18 && EndIsClean(x) && KeyOf(x) == keys[q] && (!x->Left || x->Left->Parent == x) && (!x->Right || x->Right->Parent == x)); if (q == n - 1) CHECK(h->Right == x); } CHECK(q == n);
}
static int Put(int* keys, int n, int k) { int i = 0; while (i < n && Less(keys[i], k)) ++i; if (i < n && keys[i] == k) return -1; for (int j = n; j > i; --j) keys[j] = keys[j - 1]; keys[i] = k; return i; }
static void Drop(Node* x) { if (x) { Drop(x->Left); Drop(x->Right); free(x); } }
static Node* Nth(const Tree* t, int i) { Node* x = t->Header->Left; while (i--) x = NextOf(x); return x; }
static void MapTest(bool zero)
{
    for (int turn = 0; turn < 1500; ++turn) {
        Tree t; Node header; int keys[40], n = 0, i; EmptyTree(&t, &header); FreshHeap(); g_rebalanced = 0; int range = 1 + Random(60);
        for (i = 0; i < 24; ++i) {
            int k = Random(2) ? Random(range) : -Random(range), pair[2] = { k, 1000 + i }, slot = Put(keys, n, k); n += slot >= 0;
            if (turn % 2) { int* p = Function(&t, 0, &k); Node* x = (Node*)((char*)p - 0x14); CHECK(KeyOf(x) == k); if (slot >= 0) { CHECK(SizeOf(x) == 0x18 && Nth(&t, slot) == x); if (zero) CHECK(*p == 0); *p = k * 3; } CHECK(*p == k * 3); }
            else { Node *result = 0, *place = n - (slot >= 0) ? Nth(&t, Random(n - (slot >= 0) + 1)) : t.Header; CHECK(InsertAt(&t, 0, &result, place, pair) == &result); CHECK(KeyOf(result) == k && (slot < 0 || SizeOf(result) == 0x18 && Nth(&t, slot) == result)); if (slot >= 0) { CHECK(At<int>(result, 0x14) == 1000 + i); At<int>(result, 0x14) = k * 3; } else CHECK(At<int>(result, 0x14) == k * 3); }
            CHECK(g_rebalanced == n && g_mallocs == n); CheckTree(&t, keys, n); if (g_fails) return;        // a tree that is wrong is not walked again
        }
        Drop(header.Parent); HeapIsEmpty();
    }
}
#pragma comment(linker, "/alternatename:@Function@12=??A?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEAAJABW4EIdleStateGroup@@@Z")
#pragma comment(linker, "/alternatename:@InsertAt@20=?insert_unique@?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@2@@2@U32@ABU?$pair@$$CBW4EIdleStateGroup@@J@2@@Z")
static bool Less(int a, int b) { return a < b; }
int main()
{
    MapTest(true);
    printf(g_fails ? "00802190_TEST FAIL\n" : "00802190_TEST PASS\n");
    return g_fails ? 1 : 0;
}
