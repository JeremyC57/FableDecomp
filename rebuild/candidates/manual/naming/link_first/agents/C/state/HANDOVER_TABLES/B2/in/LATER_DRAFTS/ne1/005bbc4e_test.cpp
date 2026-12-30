// Behaviour test for 0x005BBC4E: std::map<EClothingSuitPart, bool>::operator[]
// Keys in several orders: a new key gets a node with the value false, a known one its old value, and the tree stays in order. _M_lower_bound and the balancing are the test's own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; int Key; bool Value; };
struct Tree { TNode* Header; unsigned int Count; char Less; };
static TNode g_nodes[8]; static TNode g_header; static Tree g_tree;
static TNode* Half(int from, int to, TNode* parent) { if (from >= to) return 0; int k = (from + to) / 2; TNode* n = &g_nodes[k]; n->Parent = parent; n->Left = Half(from, k, n); n->Right = Half(k + 1, to, n); return n; }
static void BuildTree(int n) { g_tree.Header = &g_header; g_tree.Count = n; g_header.Parent = Half(0, n, &g_header); g_header.Left = n ? &g_nodes[0] : &g_header; g_header.Right = n ? &g_nodes[n - 1] : &g_header; g_header.Color = false; }

extern "C" bool* __fastcall Function(Tree* self, void*, const int* key);
#pragma comment(linker, "/alternatename:@Function@12=??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEAA_NABW4EClothingSuitPart@@@Z")
extern "C" TNode* __fastcall LowerBound(const Tree* self, void*, const int* key) { TNode* y = self->Header; for (TNode* x = y->Parent; x; ) if (x->Key < *key) x = x->Right; else { y = x; x = x->Left; } return y; }
extern "C" void __cdecl Rebalance(TNode* x, TNode** root) { x->Color = false; }
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z=@LowerBound@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static TNode* Next(TNode* n) { if (n->Right) { n = n->Right; while (n->Left) n = n->Left; return n; } TNode* y = n->Parent; while (n == y->Right) { n = y; y = y->Parent; } return n->Right != y ? y : n; }
int main()
{
    static const int order[4][7] = { { 1, 2, 3, 4, 5, 6, 7 }, { 7, 6, 5, 4, 3, 2, 1 }, { 4, 2, 6, 1, 3, 5, 7 }, { 4, -1, 4, 9, 4, -1, 2 } };
    for (int k = 0; k < 4; ++k) {
        Fresh(); BuildTree(0); bool have[12] = { 0 }, value[12] = { 0 }; int count = 0;
        for (int i = 0; i < 7; ++i) { int key = order[k][i]; Poison(); bool* p = Function(&g_tree, 0, &key); CHECK(*(unsigned char*)p == (have[key + 1] && value[key + 1])); CHECK(*(int*)((char*)p - 4) == key); if (!have[key + 1]) { have[key + 1] = true; ++count; } *(int*)p = 0; *p = value[key + 1] = (i & 1) == 0; CHECK(g_tree.Count == (unsigned)count && g_mallocs == count); }
        int seen = 0, last = -99; for (TNode* n = g_header.Left; n != &g_header; n = Next(n)) { CHECK(n->Key > last && have[n->Key + 1] && n->Value == value[n->Key + 1]); last = n->Key; ++seen; } CHECK(seen == count && g_header.Right->Key == last);
    }
    printf(g_fails ? "005bbc4e_TEST FAIL\n" : "005bbc4e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
