// Behaviour test of 0x00AD01F0, _S_minimum of the tree of map<unsigned long, float>, run on the row's own object.
// Expected from the code of Fable.exe: the links at +0x08 are followed until one is null; that node is returned, the given one when it has no left node. The tree stays. The links at +0x04
// and +0x0C are not used.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; };
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static Node g_nodes[6]; static int g_fails;
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\n", what, run); } }
extern "C" Node* __cdecl Function(Node* node);
#pragma comment(linker, "/alternatename:_Function=?_S_minimum@?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@KAPAU?$_Rb_tree_node@U?$pair@$$CBKM@std@@@2@PAU32@@Z")
int main()
{
    for (int run = 0; run < 6; ++run) {   // 0 <- 1 <- .. <- run by left links; parent and right lead elsewhere
        for (int i = 0; i < 6; ++i) { g_nodes[i].Black = i & 1; g_nodes[i].Parent = &g_nodes[5 - i]; g_nodes[i].Left = i ? &g_nodes[i - 1] : 0; g_nodes[i].Right = &g_nodes[(i + 3) % 6]; }
        g_nodes[2].Left = run & 1 ? &g_nodes[1] : 0; Node saved[6]; memcpy(saved, g_nodes, sizeof saved);
        setjmp(g_before); Node* result = Function(&g_nodes[run]); setjmp(g_after); Check(Kept(), "registers", run);
        Check(result == &g_nodes[run >= 2 && !(run & 1) ? 2 : 0] && !memcmp(saved, g_nodes, sizeof saved), "node", run);
    }
    printf(g_fails ? "00ad01f0_TEST FAIL\n" : "00ad01f0_TEST PASS\n"); return g_fails ? 1 : 0;
}
