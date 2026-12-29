// Behaviour test for 0x005F9714: the unique insert with a hint of std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, ...>
// linked with the row's own object, which also holds the insert without a hint; _M_insert is the test's own function. Every branch: hint at the begin, at the end, inside.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SNode { long Color; SNode* Parent; SNode* Left; SNode* Right; long Key; };                // key at +0x10; Color 0 red, 1 black (one byte in the tree)
struct STree { SNode* Header; unsigned long Count; };
static SNode g_h, g_n[4], g_new; static STree g_tree;
static int g_inserts; static SNode *g_x, *g_y, *g_w; static const long* g_value; static void* g_result;
extern "C" SNode** __fastcall Insert(STree* self, int, SNode** result, SNode* x, SNode* y, const long* value, SNode* w)
{
    CHECK(self == &g_tree); ++g_inserts; g_result = result; g_x = x; g_y = y; g_value = value; g_w = w; *result = &g_new; return result;
}
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@2@0@Z=@Insert@28")

static bool g_direct;
extern "C" SNode** __fastcall Function(STree* self, int, SNode** result, SNode* hint, const long* value);
#pragma comment(linker, "/alternatename:@Function@20=?insert_unique@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@2@@Z")
//        20
//    10      40        g_n[0] = 10, g_n[1] = 20, g_n[2] = 30, g_n[3] = 40
//           30
static void Build(long base)
{
    memset(&g_h, 0, sizeof(g_h)); memset(g_n, 0, sizeof(g_n));
    for (int i = 0; i < 4; ++i) { g_n[i].Key = base + 10 * (i + 1); g_n[i].Color = 1; }
    g_h.Parent = g_n + 1; g_h.Left = g_n; g_h.Right = g_n + 3; g_n[1].Parent = &g_h;
    g_n[1].Left = g_n; g_n[0].Parent = g_n + 1; g_n[1].Right = g_n + 3; g_n[3].Parent = g_n + 1; g_n[3].Left = g_n + 2; g_n[2].Parent = g_n + 3;
    g_tree.Header = &g_h; g_tree.Count = 4;
}
static SNode* Call(SNode* hint, const long& key)
{
    SNode* result[2] = { 0, (SNode*)0x1234 }; g_inserts = 0; g_value = 0; g_result = 0;
    CHECK(Function(&g_tree, 0, result, hint, &key) == result && result[1] == (SNode*)0x1234);
    CHECK(g_inserts == 0 || g_value == &key);
    g_direct = g_result == result;                                             // with the hint used _M_insert writes the caller's iterator itself
    return result[0];
}
static void There(SNode* hint, long key) { CHECK(Call(hint, key) == hint && g_inserts == 0); }
static void Below(SNode* hint, long key, SNode* x, SNode* y, SNode* w) { CHECK(Call(hint, key) == &g_new && g_inserts == 1 && g_direct && g_x == x && g_y == y && g_w == w); }
// the hint does not fit: the place is searched from the root
static void Plain(SNode* hint, long key)
{
    SNode *y = &g_h, *p = g_h.Parent, *same = 0, *got = Call(hint, key);
    while (p) { y = p; if (p->Key == key) same = p; p = key < p->Key ? p->Left : p->Right; }
    if (same) { CHECK(got == same && g_inserts == 0); return; }
    CHECK(got == &g_new && g_inserts == 1 && !g_direct && g_y == y && g_w == 0 && g_x == (y == g_h.Left && (y == &g_h || key < y->Key) ? y : 0));
}
int main()
{
    static const long bases[2] = { 0, -25 };                                   // the second time the keys pass zero
    for (int k = 0; k < 2; ++k) {
        long b = bases[k]; Build(b);
        SNode *a = g_n, *n20 = g_n + 1, *c = g_n + 2, *d = g_n + 3;
        // the hint is the first node
        Below(a, b + 5, a, a, 0); There(a, b + 10); Below(a, b + 15, 0, a, a); Plain(a, b + 20); Plain(a, b + 25);
        // the hint is the end
        Below(&g_h, b + 45, 0, d, &g_h); Plain(&g_h, b + 40); Plain(&g_h, b + 35);
        // the hint is inside, the key before it
        Below(c, b + 25, c, c, 0); Below(n20, b + 15, 0, a, a); Plain(n20, b + 10); Plain(n20, b + 5); Below(d, b + 35, 0, c, c);
        // the hint is inside, the key at it or behind it
        There(n20, b + 20); There(c, b + 30); There(d, b + 40);
        Below(n20, b + 25, c, c, 0); Below(c, b + 35, 0, c, c); Below(d, b + 45, 0, d, d); Plain(c, b + 40); Plain(c, b + 45); Plain(n20, b + 35);
        // the first node with a right child: the new node goes left below the next one
        a->Right = &g_new; g_new.Parent = a; g_new.Left = g_new.Right = 0; g_new.Color = 1; g_new.Key = b + 14; Below(a, b + 12, &g_new, &g_new, 0); Plain(a, b + 14); g_new.Key = 0;
        // the node before the hint has a left child only: the free place is its right one
        Build(b); a->Left = &g_new; g_new.Parent = a; g_new.Left = g_new.Right = 0; g_new.Color = 1; g_new.Key = b + 1; g_h.Left = &g_new; Below(n20, b + 15, 0, a, a); g_new.Key = 0;
        // one node only
        Build(b); g_n[1].Left = g_n[1].Right = 0; g_h.Left = g_h.Right = n20; g_tree.Count = 1; Below(n20, b + 25, 0, n20, n20); Below(n20, b + 15, n20, n20, 0); There(n20, b + 20);
    }
    memset(&g_h, 0, sizeof(g_h)); g_h.Left = g_h.Right = &g_h; g_tree.Count = 0; Plain(&g_h, 7);                                                    // the empty tree
    printf(g_fails ? "005f9714_TEST FAIL\n" : "005f9714_TEST PASS\n");
    return g_fails ? 1 : 0;
}
