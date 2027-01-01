// Behaviour test of 0x00C1B7D0, run on the object of the unit: takes the node with the key out (through the remembered node if that has the key), repairs the tree, frees the node and forgets the remembered one, 0; an unknown key 3 and nothing changes.
#define ROW "00c1b7d0"
#define PASS "00c1b7d0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
// takes the node with `key` out, without the repair; returns the node whose place has been filled, and in `black` whether the tree lost a black node
static Node* Out(Node* z, bool* black, Node** freed)
{
    Node* y = z; if (z->Left != g_nil && z->Right != g_nil) for (y = z->Right; y->Left != g_nil;) y = y->Left; Node* x = y->Left == g_nil ? y->Right : y->Left;
    x->Parent = y->Parent; if (!y->Parent) g_map.Root = x; else (y == y->Parent->Left ? y->Parent->Left : y->Parent->Right) = x; z->Key = y->Key; z->Value = y->Value; *black = y->Colour == 0; *freed = y; return x;
}
static void Test()
{
    g_watch = true; int two = 0, cached = 0;
    for (int run = 0; run < 2000; ++run) {
        int n = run % 40; bool known = n && run % 5; Tree(n); Node* z = known ? &g_node[Random(n)] : 0; unsigned long key = known ? z->Key : NewKey(); int mode = run % 3; g_map.LastFound = mode == 0 || !n ? 0 : mode == 1 && known ? z : &g_node[Random(n)]; cached += g_map.LastFound == z; Take(0);
        bool black; Node* freed = 0; if (known) { two += z->Left != g_nil && z->Right != g_nil; Node* x = Out(z, &black, &freed); if (black) RefRemoveFix(&g_map.Root, g_nil, x); g_map.LastFound = 0; } Take(1); Put(0); Quiet(); g_deleted = 0;
        CHECK(Dirty(&g_map)->Remove(&key) == (known ? 0 : 3)); Take(2); CHECK(Same(1, 2)); CHECK(g_deleted == freed); ORDER(known ? "d" : ""); Sound(known ? n - 1 : n);
    }
    CHECK(two > 200 && cached > 300);
}
