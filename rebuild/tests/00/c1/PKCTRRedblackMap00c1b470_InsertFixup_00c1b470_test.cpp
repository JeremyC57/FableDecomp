// Behaviour test of 0x00C1B470, run on the object of the unit: repairs the tree after a red node has been hung in: 1500 random trees, word for word as a second statement of the rules does it, and the result is a red-black tree.
#define ROW "00c1b470"
#define PASS "00c1b470_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    int turned = 0;
    for (int run = 0; run < 1500; ++run) {
        int n = run % 40; Tree(n); Node* z = Hang(NewKey(), 1); Take(0); Node* root = g_map.Root; RefInsertFix(&g_map.Root, g_nil, z); turned += root != g_map.Root; Take(1); Put(0); Dirty(&g_map)->InsertFixup(z); Take(2); CHECK(Same(1, 2)); Sound(n + 1);
    }
    CHECK(turned > 50); ORDER("");
}
