// Behaviour test of 0x00C1B250, run on the object of the unit: turns a node down to the right, on 600 random search trees, word for word as a second statement of the rule does it.
#define ROW "00c1b250"
#define PASS "00c1b250_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    int turned = 0;
    for (int run = 0; run < 600; ++run) {
        int n = 2 + run % 30; Tree(n); Node* x = &g_node[Random(n)]; if (x->Left == g_nil) continue; ++turned; Take(0); Turn(&g_map.Root, g_nil, x, 1); Take(1); CHECK(!Same(0, 1)); Put(0); Dirty(&g_map)->RotateRight(x); Take(2); CHECK(Same(1, 2)); Node* o[64]; CHECK(Walk(g_map.Root, 0, o, 0) == n);
    }
    CHECK(turned > 200); ORDER("");
}
