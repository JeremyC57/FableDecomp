// Links the row's object: erase(const key&) of the tree of std::map<CThingCreatureBase*, CAttackingCombatantInfo*>. The range of the key goes to erase(first, last) (bound here), the number of
// its elements is returned. Trees of several shapes; equal keys are laid in too, so that the number is more than one.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef unsigned long TKey;
struct Node { long Colour; Node *Up, *Left, *Right; TKey Key; };
struct Tree { Node* Header; unsigned int Count; long Compare; };
extern "C" unsigned int __fastcall Row(Tree* self, int, const TKey* key);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?erase@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@@std@@QAEIABQAVCThingCreatureBase@@@Z")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@2@@2@0@Z=@EraseRange@16")
static const void *g_self, *g_first, *g_last; static int g_calls = 0;
extern "C" void __fastcall EraseRange(Tree* self, int, Node* first, Node* last) { ++g_calls; g_self = self; g_first = first; g_last = last; }
static Node g_header, g_nodes[16];
static void Insert(Tree& t, int i, TKey key)                         // a plain search tree, an equal key behind its equals
{
    Node *n = g_nodes + i, *up = t.Header, *at = t.Header->Up; bool left = true; n->Key = key; n->Left = n->Right = 0;
    while (at) { up = at; left = key < at->Key; at = left ? at->Left : at->Right; }
    n->Up = up; if (up == t.Header) { t.Header->Up = t.Header->Left = t.Header->Right = n; } else if (left) { up->Left = n; if (up == t.Header->Left) t.Header->Left = n; } else { up->Right = n; if (up == t.Header->Right) t.Header->Right = n; }
    ++t.Count;
}
static void Check(Tree& t, int nodes, TKey key)
{
    Node *first = t.Header, *last = t.Header; unsigned int n = 0; int i;                      // the first node not less than the key and the first greater one, by hand
    for (i = nodes - 1; i >= 0; --i) { if (g_nodes[i].Key == key) ++n; if (!(g_nodes[i].Key < key) && (first == t.Header || !(first->Key < g_nodes[i].Key))) first = g_nodes + i; }
    for (i = nodes - 1; i >= 0; --i) if (key < g_nodes[i].Key && (last == t.Header || !(last->Key < g_nodes[i].Key))) last = g_nodes + i;
    g_calls = 0; CHECK(Row(&t, 0, &key) == n); CHECK(g_calls == 1 && g_self == &t && g_first == first && g_last == last);
}
int main()
{
    static const TKey keys[5] = { 0x1000, 0x2000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFF0 }, others[3] = { 0, 0x3000, 0xFFFFFFFF };
    static const int orders[5][9] = { { 0, 1, 2, 3, 4, 4, 2, 2, 0 }, { 4, 3, 2, 1, 0, 2, 2, 4, 1 }, { 2, 0, 4, 1, 3, 2, 2, 3, 3 }, { 2, 2, 2, 2, 2, 2, 2, 2, 2 }, { 1, 4, 0, 3, 2, 1, 1, 0, 4 } };
    int c, n, i;
    for (c = 0; c < 5; ++c) for (n = 0; n <= 9; ++n) {
        Tree t = { &g_header, 0, 0 }; g_header.Colour = 0; g_header.Up = 0; g_header.Left = g_header.Right = &g_header;
        for (i = 0; i < n; ++i) Insert(t, i, keys[orders[c][i]]);
        for (i = 0; i < 5; ++i) Check(t, n, keys[i]);
        for (i = 0; i < 3; ++i) Check(t, n, others[i]);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006f3340_TEST PASS\n");
    return 0;
}
