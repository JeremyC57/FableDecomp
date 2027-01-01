// Behaviour test of 0x00C1B560, run on the object of the unit: repairs the tree after a black node has gone: 1500 random trees, word for word as a second statement of the rules does it, and the result is a red-black tree.
#define ROW "00c1b560"
#define PASS "00c1b560_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
// takes the node with `key` out, without the repair; returns the node whose place has been filled, and in `black` whether the tree lost a black node
static Node* Out(Node* z, bool* black, Node** freed)
{
    Node* y = z; if (z->Left != g_nil && z->Right != g_nil) for (y = z->Right; y->Left != g_nil;) y = y->Left; Node* x = y->Left == g_nil ? y->Right : y->Left;
    x->Parent = y->Parent; if (!y->Parent) g_map.Root = x; else (y == y->Parent->Left ? y->Parent->Left : y->Parent->Right) = x; z->Key = y->Key; z->Value = y->Value; *black = y->Colour == 0; *freed = y; return x;
}
static void Test()
{
    int repaired = 0;
    for (int run = 0; run < 1500; ++run) {
        int n = 1 + run % 40; Tree(n); bool black; Node* freed; Node* x = Out(&g_node[Random(n)], &black, &freed); if (!black) continue; ++repaired; Take(0); RefRemoveFix(&g_map.Root, g_nil, x); Take(1); Put(0); Dirty(&g_map)->DeleteFixup(x); Take(2); CHECK(Same(1, 2)); Sound(n - 1);
    }
    CHECK(repaired > 400); ORDER("");
}
