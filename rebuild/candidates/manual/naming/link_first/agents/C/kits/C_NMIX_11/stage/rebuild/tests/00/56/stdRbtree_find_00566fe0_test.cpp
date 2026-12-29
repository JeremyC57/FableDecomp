// Behaviour test for 0x00566FE0: _Rb_tree::find of the map of the online scoreboard by its activity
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
#pragma comment(linker, "/alternatename:@Function@16=??$find@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@2@@1@ABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z")
int main()
{
    g_map[0] = &g_head;
    for (int n = 0; n < 20; ++n) {
        g_head.Parent = Build(0, n, &g_head); g_head.Key = 0x55;
        for (long key = -13; key < 60; ++key) { Node* r = 0; Node** p = Function(g_map, 0, &r, &key); int m = key + 9; CHECK(p == &r); CHECK(r == (m >= 0 && m % 3 == 0 && m / 3 < n ? &g_node[m / 3] : &g_head)); }
    }
    printf(g_fails ? "00566fe0_TEST FAIL\n" : "00566fe0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
