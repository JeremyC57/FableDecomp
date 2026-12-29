// Links the row's object: _M_insert of the tree of std::map<EDamageAttribute, CHeroStatIncreaseData>. A new node of 32 bytes goes to the left of y as the case
// table of this test says, else to the right; the ends and the root of the header follow, the tree is rebalanced (bound here), the count grows by
// one and the node is returned. The inner map is copied by its constructor (bound here).
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Tree;
struct Node { long Colour; Node *Up, *Left, *Right; long Key; };      // the value follows the key at +0x14
struct Tree { Node* Header; unsigned int Count; long Compare; };
static bool Empty(const Tree& t) { return t.Count == 0 && t.Header->Up == 0 && t.Header->Left == t.Header && t.Header->Right == t.Header; }
extern "C" Node** __fastcall Row(Tree* self, int, Node** result, Node* x, Node* y, const long* value, Node* w);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@2@0@Z")
#pragma comment(linker, "/alternatename:??0?$map@W4EHeroExperienceStatCategory@@MU?$less@W4EHeroExperienceStatCategory@@@std@@V?$allocator@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@@3@@std@@QAE@ABV01@@Z=@MapCopy@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static int g_maps = 0, g_balanced = 0; static const void *g_to, *g_from, *g_node, *g_rootAt; static bool g_linked;
extern "C" void* __fastcall MapCopy(void* self, int, const void* other) { ++g_maps; g_to = self; g_from = other; return self; }
extern "C" void __cdecl Rebalance(Node* node, Node** root) { ++g_balanced; g_node = node; g_rootAt = root; g_linked = node->Up != 0 && node->Left == 0 && node->Right == 0; }
int main()
{
    // the header as y: an empty tree
    Node header, y, x, *made = 0; long value[4] = { 40, 1, 2, 3 }; int c; Tree t = { &header, 0, 0 };
    header.Up = 0; header.Left = header.Right = &header;
    CHECK(Row(&t, 0, &made, &header, &header, value, 0) == &made);
    CHECK(IsBlock(made, 32) && made->Key == 40 && made->Up == &header && made->Left == 0 && made->Right == 0 && t.Count == 1);
    CHECK(header.Up == made && header.Left == made && header.Right == made && g_maps == 1 && g_to == &made->Key + 1 && g_from == value + 1);
    CHECK(g_balanced == 1 && g_node == made && g_rootAt == &header.Up && g_linked);
    for (c = 0; c < 64; ++c) {                                       // y a node: x given or not, w given or not, the key less / equal / greater, y at an end or not
        bool hasX = (c & 1) != 0, hasW = (c & 2) != 0, leftEnd = (c & 4) != 0, rightEnd = (c & 8) != 0; int key = 39 + (c >> 4); bool left; Node other;
        if (key > 41) continue;
        left = !hasW && (hasX || key < 40);
        std::memset(&y, 0, sizeof(y)); y.Key = 40; y.Left = y.Right = &other; header.Up = &y; header.Left = leftEnd ? &y : &other; header.Right = rightEnd ? &y : &other;
        value[0] = key; made = 0; t.Count = 7; g_balanced = g_maps = 0; g_linked = false;
        CHECK(Row(&t, 0, &made, hasX ? &x : 0, &y, value, hasW ? &x : 0) == &made);
        CHECK(IsBlock(made, 32) && made->Key == key && made->Up == &y && made->Left == 0 && made->Right == 0 && t.Count == 8);
        CHECK(y.Left == (left ? made : &other)); CHECK(y.Right == (left ? &other : made)); CHECK(header.Up == &y);
        CHECK(header.Left == (leftEnd ? (left ? made : &y) : &other)); CHECK(header.Right == (rightEnd ? (left ? &y : made) : &other));
        CHECK(g_maps == 1 && g_to == &made->Key + 1 && g_from == value + 1); CHECK(g_balanced == 1 && g_node == made && g_rootAt == &header.Up && g_linked);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dcbf0_TEST PASS\n");
    return 0;
}
