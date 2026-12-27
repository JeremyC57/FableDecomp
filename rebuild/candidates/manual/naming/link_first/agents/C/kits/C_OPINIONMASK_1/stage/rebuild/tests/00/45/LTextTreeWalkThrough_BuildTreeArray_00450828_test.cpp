// Behaviour test for 0x00450828, _M_erase of the tree of map<EOpinionDeedType, bool>, linked with the row's object: it frees every node of the subtree exactly once, a node after
// its right subtree and before its left one, and nothing for an empty subtree. malloc and free are the test's own; a freed node is overwritten, so a later read of it ends the walk wrong.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; unsigned long value[2]; };
static Node g_node[8];
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
static int g_watch = 0, g_frees = 0, g_order[16];

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { ++g_frees; return 0; }                                   // an allocation makes the count wrong
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p)
{
    if (!g_watch) return;
    int i = (int)((Node*)p - g_node);
    if (g_frees < 16) g_order[g_frees] = i;
    ++g_frees;
    if (i >= 0 && i < 8) { g_node[i].left = g_node[i].right = 0; }
}

extern "C" void __fastcall Erase(void* self, void*, Node* subtree);
#pragma comment(linker, "/alternatename:@Erase@12=?_M_erase@?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@Z")

static int Check(const char* what, Node* subtree, int count, const int* order)
{
    static unsigned long tree[3];
    tree[0] = 0x11111111; tree[1] = 0x22222222; tree[2] = 0x33333333;
    g_frees = 0; g_watch = 1; Erase(tree, 0, subtree); g_watch = 0;
    int good = g_frees == count && tree[0] == 0x11111111 && tree[1] == 0x22222222 && tree[2] == 0x33333333;
    for (int i = 0; good && i < count; ++i) good = g_order[i] == order[i];
    if (!good) printf("FAIL %s: %d frees\n", what, g_frees);
    return good;
}
static void Link(int node, int left, int right)
{
    g_node[node].left = left < 0 ? 0 : g_node + left; g_node[node].right = right < 0 ? 0 : g_node + right;
}

int main()
{
    // 0 has the subtrees 1 (left) and 2 (right); 1 has 3 and 4, 2 has 5 and 6
    static const int wanted[] = { 6, 2, 5, 0, 4, 1, 3 };
    static const int leftOnly[] = { 0, 1, 3 };
    static const int rightOnly[] = { 6, 2, 0 };
    if (!Check("empty", 0, 0, 0)) return 1;
    memset(g_node, 0, sizeof g_node); Link(0, 1, 2); Link(1, 3, 4); Link(2, 5, 6);
    if (!Check("full", g_node, 7, wanted)) return 1;
    memset(g_node, 0, sizeof g_node); Link(0, 1, -1); Link(1, 3, -1);
    if (!Check("left only", g_node, 3, leftOnly)) return 1;
    memset(g_node, 0, sizeof g_node); Link(0, -1, 2); Link(2, -1, 6);
    if (!Check("right only", g_node, 3, rightOnly)) return 1;
    printf("LTextTreeWalkThrough_00450828_TEST PASS\n");
    return 0;
}
