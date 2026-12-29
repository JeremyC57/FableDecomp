// Behaviour test for 0x0059B246: the unique insert of std::_Rb_tree<FRONTEND_SCREEN, pair<FRONTEND_SCREEN const, NUISystem::CComponent*>, _Select1st<pair<FRONTEND_SCREEN const, NUISystem::CComponent*> >, less<FRONTEND_SCREEN >, allocator<pair<FRONTEND_SCREEN const, NUISystem::CComponent*> > >
// linked with the row's own object; _M_insert is the test's own function. A key that is there already gives its node and false.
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
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_SCREEN@@@3@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@2@0@Z=@Insert@28")

struct SResult { SNode* Node; unsigned char Inserted; char Rest[3]; };
extern "C" SResult* __fastcall Function(STree* self, int, SResult* result, const long* value);
#pragma comment(linker, "/alternatename:@Function@16=?insert_unique@?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_SCREEN@@@3@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@2@@Z")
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
static void Try(long key, SNode* x, SNode* y, SNode* found)                 // found: the node with this key; else the insert below y, x given or not
{
    SResult result = { 0, 0x77, { 0x11, 0x22, 0x33 } }; g_inserts = 0;
    CHECK(Function(&g_tree, 0, &result, &key) == &result && result.Rest[0] == 0x11 && result.Rest[1] == 0x22 && result.Rest[2] == 0x33);
    if (found) { CHECK(g_inserts == 0 && result.Node == found && result.Inserted == 0); return; }
    CHECK(g_inserts == 1 && result.Node == &g_new && result.Inserted == 1);
    CHECK(g_x == x && g_y == y && g_w == 0 && g_value == &key);
}
int main()
{
    static const long bases[2] = { 0, (long)-25 };                               // the second time the keys pass zero
    for (int k = 0; k < 2; ++k) {
        long b = bases[k]; Build(b);
        Try(b + 5, g_n, g_n, 0);                                               // smaller than all: the leftmost node, x = y
        Try(b + 15, 0, g_n, 0); Try(b + 25, 0, g_n + 2, 0); Try(b + 35, 0, g_n + 2, 0); Try(b + 45, 0, g_n + 3, 0);
        for (int i = 0; i < 4; ++i) Try(b + 10 * (i + 1), 0, 0, g_n + i);      // each key that is there
    }
    Build(0); Try(-1, g_n, g_n, 0);                                              // with a sign smaller than all
    memset(&g_h, 0, sizeof(g_h)); g_h.Left = g_h.Right = &g_h; g_tree.Count = 0; Try(7, &g_h, &g_h, 0);                                              // the empty tree
    printf(g_fails ? "0059b246_TEST FAIL\n" : "0059b246_TEST PASS\n");
    return g_fails ? 1 : 0;
}
