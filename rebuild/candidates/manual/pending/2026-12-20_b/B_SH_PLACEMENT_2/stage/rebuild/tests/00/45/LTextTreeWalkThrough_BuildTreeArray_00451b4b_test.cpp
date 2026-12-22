// Behaviour test for 0x00451B4B std::_Rb_tree<long, pair<const long, CCharString>, ...>::_M_erase: the right subtree by recursion, the left one by iteration;
// every node's value is destroyed once and its block freed once, without rebalancing.
#include <cstdio>
#include <cstdlib>

static int g_destroyCount = 0;
static int g_freeCount = 0;

struct CMapValue {                                  // pair<const long, CCharString>
    long key;
    void* text;
    void Destroy() { ++g_destroyCount; }
};

struct CTreeNode {
    char color;
    CTreeNode* parent;                              // +0x04
    CTreeNode* left;                                // +0x08
    CTreeNode* right;                               // +0x0c
    CMapValue value;                                // +0x10
};

static void FreeTreeNode(void* p) { ++g_freeCount; std::free(p); }

struct CStringTree {
    void _M_erase(CTreeNode* x)
    {
        while (x != 0) {
            _M_erase(x->right);
            CTreeNode* y = x->left;
            x->value.Destroy();
            FreeTreeNode(x);
            x = y;
        }
    }
};

static CTreeNode* mk(CTreeNode* left, CTreeNode* right)
{
    CTreeNode* n = (CTreeNode*)std::calloc(1, sizeof(CTreeNode));
    n->left = left;
    n->right = right;
    return n;
}

int main()
{
    CStringTree tree;
    tree._M_erase(0);
    if (g_freeCount != 0 || g_destroyCount != 0) { std::printf("FAIL empty\n"); return 1; }

    tree._M_erase(mk(mk(0, 0), mk(0, mk(0, 0))));   // root, a left child, a right child with a right child of its own
    if (g_freeCount == 4 && g_destroyCount == 4) {
        std::printf("LTextTreeWalkThrough_00451b4b_TEST PASS\n");
        return 0;
    }
    std::printf("FAIL free=%d destroy=%d\n", g_freeCount, g_destroyCount);
    return 1;
}
