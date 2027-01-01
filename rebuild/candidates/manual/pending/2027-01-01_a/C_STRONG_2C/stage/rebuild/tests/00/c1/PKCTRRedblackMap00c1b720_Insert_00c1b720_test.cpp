// Behaviour test of 0x00C1B720, run on the object of the unit: a known key 2, no memory 1, neither changes the tree; else a red node at its place in the unsigned order, repaired, the remembered node forgotten, 0.
#define ROW "00c1b720"
#define PASS "00c1b720_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    g_watch = true;
    for (int run = 0; run < 1000; ++run) {
        int n = run % 40; Tree(n); g_map.LastFound = n ? &g_node[0] : g_nil; SOpenFile file, *value = &file; unsigned long key = NewKey(); if (n && run % 4 == 1) key = g_node[Random(n)].Key; g_none = run % 9 == 4; bool known = Has(g_map.Root, key); Quiet(); Take(0);
        long r = Dirty(&g_map)->Insert(&key, &value);
        if (known || g_none) { CHECK(r == (known ? 2 : 1)); Take(1); CHECK(Same(0, 1)); ORDER(known ? "" : "n"); continue; }
        CHECK(r == 0 && g_map.LastFound == 0 && g_size == sizeof(Node)); ORDER("n"); Node* x = (Node*)g_block[0]; CHECK(x->Key == key && x->Value == &file); Sound(n + 1); CHECK(Has(g_map.Root, key));
        Put(0); memset(&g_node[n], 0x5a, sizeof(Node)); Node* z = Hang(key, 1); RefInsertFix(&g_map.Root, g_nil, z); Node* a[64]; int k = Walk(g_map.Root, 0, a, 0); char want[64][3]; for (int i = 0; i < k; ++i) { want[i][0] = (char)a[i]->Colour; want[i][1] = a[i]->Parent ? (char)(a[i]->Parent - g_node) : -1; }
        Put(0); g_nextBlock = 0; Dirty(&g_map)->Insert(&key, &value); Walk(g_map.Root, 0, a, 0); for (int j = 0; j < k; ++j) CHECK((char)a[j]->Colour == want[j][0] && (a[j]->Parent ? a[j]->Parent == x ? (char)n : (char)(a[j]->Parent - g_node) : -1) == want[j][1]); g_log[0] = 0;
    }
    SOpenFile* v = 0; unsigned long fresh = 1; SWEEP((Tree(5), fresh = NewKey(), Take(0)), Dirty(&g_map)->Insert(&fresh, &v), (Take(1), Same(0, 1)), 1);
}
