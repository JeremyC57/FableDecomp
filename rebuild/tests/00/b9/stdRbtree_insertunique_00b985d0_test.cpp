// Links the row's object: std::_Rb_tree<long, pair<const long, map<long, CCountedPointer<CEngineSceneMap> > >, ..>::insert_unique(hint, value). Trees of 0 to 7 nodes in five shapes, every hint and every key around and on the present ones: the value goes in at the hint when the
// hint's neighbours bracket it (a free link of the right node), a key that is there gives its node back, else the unhinted insert_unique is asked. _M_insert and that one are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { long Color; Node *Parent, *Left, *Right; long Key; };                 // the header's Parent is the root, Left the first node, Right the last
struct Tree { Node* Header; unsigned long Count; };
struct Found { Node* At; bool New; };
static Tree g_tree; static Node g_head, g_nodes[16]; static int g_n = 0, g_plain = 0, g_hinted = 0; static const long* g_value;
static inline bool Less(const long& a, const long& b) { return a < b; }
static long KeyOf(int rank) { return (rank - 6) * 1000; }                             // negative ones too
static Node* Build(int lo, int hi, int shape, Node* parent)
{
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo - 1) * shape / 4; Node* n = &g_nodes[mid]; n->Color = 1; n->Parent = parent; n->Key = KeyOf(2 * mid + 1); n->Left = Build(lo, mid, shape, n); n->Right = Build(mid + 1, hi, shape, n); return n;
}
static void Fill(int n, int shape)
{
    g_n = n; g_head.Color = 0; g_head.Parent = Build(0, n, shape, &g_head); g_head.Left = n ? &g_nodes[0] : &g_head; g_head.Right = n ? &g_nodes[n - 1] : &g_head; g_tree.Header = &g_head; g_tree.Count = n;
}
static Node* Put(Node* at, bool left, const long* value)                             // the link must be free
{
    Node* n = &g_nodes[g_n++]; n->Color = 1; n->Parent = at; n->Left = n->Right = 0; n->Key = *value; ++g_tree.Count;
    if (at == &g_head) { CHECK(g_head.Parent == 0); g_head.Parent = n; } else if (left) { CHECK(at->Left == 0); at->Left = n; } else { CHECK(at->Right == 0); at->Right = n; } return n;
}
extern "C" Node** __fastcall Insert(Tree* self, int, Node** result, Node* x, Node* y, const long* value, Node* w)
{
    ++g_hinted; CHECK(self == &g_tree && value == g_value && (w == 0 || w == y || w == &g_head) && (x == 0 || x == y)); *result = Put(y, y == &g_head || (w == 0 && (x != 0 || Less(*value, y->Key))), value); return result;
}
extern "C" Found* __fastcall InsertPlain(Tree* self, int, Found* result, const long* value)
{
    ++g_plain; CHECK(self == &g_tree && value == g_value); Node *at = &g_head, *n = g_head.Parent; bool left = true;
    while (n) { if (Less(*value, n->Key)) left = true; else if (Less(n->Key, *value)) left = false; else { result->At = n; result->New = false; return result; } at = n; n = left ? n->Left : n->Right; }
    result->At = Put(at, left, value); result->New = true; return result;
}
extern "C" Node** __fastcall Row(Tree* self, int, Node** result, Node* hint, const long* value);
#pragma comment(linker, "/alternatename:@Row@20=?insert_unique@?$_Rb_tree@JU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@2@U32@ABU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@2@@Z")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@JU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@2@0@Z=@Insert@28")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@JU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@2@@Z=@InsertPlain@16")
static int g_last, g_seen; static void Walk(const Node* n) { if (!n) return; Walk(n->Left); int r = 0; while (r < 20 && (Less(KeyOf(r), n->Key) || Less(n->Key, KeyOf(r)))) ++r; CHECK(r > g_last); g_last = r; ++g_seen; Walk(n->Right); }
int main()
{
    int n, shape, hint, rank;
    for (n = 0; n < 8; ++n) for (shape = 0; shape < 5; ++shape) for (hint = 0; hint <= n; ++hint) for (rank = 0; rank <= 2 * n; ++rank) {
        Fill(n, shape); long key = KeyOf(rank); g_value = &key; g_plain = g_hinted = 0; Node* got[3] = { 0, 0, 0 }; Node* at = hint < n ? &g_nodes[hint] : &g_head;
        CHECK(Row(&g_tree, 0, &got[1], at, &key) == &got[1]); CHECK(got[0] == 0 && got[2] == 0);
        bool there = rank % 2 == 1, same = there && rank / 2 == hint, near = n > 0 && !there && (rank / 2 == hint || (hint < n && rank / 2 == hint + 1));   // the free place `rank / 2` is before or behind the hint
        CHECK(g_plain == (same || near ? 0 : 1) && g_hinted == (near ? 1 : 0)); if (same) CHECK(got[1] == at);
        CHECK(got[1] && !Less(got[1]->Key, key) && !Less(key, got[1]->Key) && got[1] == &g_nodes[there ? rank / 2 : n] && g_n == n + !there);
        g_last = -1; g_seen = 0; Walk(g_head.Parent); CHECK(g_seen == g_n);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b985d0_TEST PASS\n");
    return 0;
}
