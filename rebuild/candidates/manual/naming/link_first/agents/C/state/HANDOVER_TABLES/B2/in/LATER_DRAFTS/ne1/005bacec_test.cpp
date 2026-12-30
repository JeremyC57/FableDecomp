// Behaviour test for 0x005BACEC: the lower bound of the tree of map<EClothingSuitPart, bool>
// Balanced trees of none to seven signed keys, asked for every key and for the ones beside it: the first node that is not less, or the header.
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

extern "C" TNode* __fastcall Function(const Tree* self, void*, const int* key);
#pragma comment(linker, "/alternatename:@Function@12=?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z")
int main()
{
    for (int n = 0; n < 8; ++n) for (int k = -7; k < 12; ++k) {
        for (int i = 0; i < 8; ++i) g_nodes[i].Key = 2 * i - 5; BuildTree(n); TNode* want = &g_header; for (int j = n; j--; ) if (g_nodes[j].Key >= k) want = &g_nodes[j]; Poison(); CHECK(Function(&g_tree, 0, &k) == want);
    }
    printf(g_fails ? "005bacec_TEST FAIL\n" : "OK_0x005bacec\n");
    return g_fails ? 1 : 0;
}
