// Behaviour test for 0x00453607 std::_Rb_tree<long, pair<const long, CCharString>, ...>::clear: a filled tree is erased from its root and the header goes back to the
// empty state; an empty tree is left alone.
#include <cstdio>

struct CTreeNode {
    char color;
    CTreeNode* parent;                              // the header's parent is the root
    CTreeNode* left;
    CTreeNode* right;
};

static int g_eraseCalls = 0;
static CTreeNode* g_erased = 0;

struct CStringTree {
    CTreeNode* _M_header;
    unsigned int _M_node_count;
    void _M_erase(CTreeNode* x) { ++g_eraseCalls; g_erased = x; }     // 0x00451B4B
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase(_M_header->parent);
            _M_header->left = _M_header;
            _M_header->parent = 0;
            _M_header->right = _M_header;
            _M_node_count = 0;
        }
    }
};

int main()
{
    CTreeNode root = { 1, 0, 0, 0 };
    CTreeNode header = { 0, &root, &root, &root };
    CStringTree tree = { &header, 5 };
    tree.clear();
    if (tree._M_node_count != 0) { std::printf("FAIL count\n"); return 1; }
    if (g_eraseCalls != 1 || g_erased != &root) { std::printf("FAIL erase\n"); return 1; }
    if (header.left != &header || header.right != &header || header.parent != 0) { std::printf("FAIL header\n"); return 1; }
    tree.clear();
    if (g_eraseCalls != 1) { std::printf("FAIL empty\n"); return 1; }
    std::printf("CTCCarryable_00453607_TEST PASS\n");
    return 0;
}
