// Behaviour test for 0x00615820: _Rb_tree::find of the map of the hero log book by its category
// Trees of 0 to 19 keys, each key of them and each one between: the node comes back, or the header when the key is not there; negative keys too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { long Color; Node* Parent; Node* Left; Node* Right; long Key; };
static Node g_head, g_node[40]; static Node* g_map[2];
static Node* Build(int lo, int hi, Node* parent) { if (lo >= hi) return 0; int m = (lo + hi) / 2; Node* n = &g_node[m]; n->Key = 3 * m - 9; n->Parent = parent; n->Left = Build(lo, m, n); n->Right = Build(m + 1, hi, n); return n; }
extern "C" Node** __fastcall Function(void* tree, void* edx, Node** result, const long* key);
#pragma comment(linker, "/alternatename:@Function@16=??$find@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@2@@1@ABW4ECategory@CHeroLogBookEntry@CHeroLogBook@@@Z")
int main()
{
    g_map[0] = &g_head;
    for (int n = 0; n < 20; ++n) {
        g_head.Parent = Build(0, n, &g_head); g_head.Key = 0x55;
        for (long key = -13; key < 60; ++key) { Node* r = 0; Node** p = Function(g_map, 0, &r, &key); int m = key + 9; CHECK(p == &r); CHECK(r == (m >= 0 && m % 3 == 0 && m / 3 < n ? &g_node[m / 3] : &g_head)); }
    }
    printf(g_fails ? "00615820_TEST FAIL\n" : "00615820_TEST PASS\n");
    return g_fails ? 1 : 0;
}
