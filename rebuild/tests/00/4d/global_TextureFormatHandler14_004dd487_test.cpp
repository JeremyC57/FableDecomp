// Behaviour test for 0x004DD487: the constructor of the tree makes an empty tree
#include "../src/compiled/00/4d/global_TextureFormatHandler14_004dd487.cpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// The header of an empty tree: red, no root, and its own leftmost and rightmost node.
static bool IsEmptyTree(void* tree)
{
    std::_Rb_tree_node_base* header = *(std::_Rb_tree_node_base**)tree;
    return header != 0 && header->_M_color == false && header->_M_parent == 0 && header->_M_left == header && header->_M_right == header && ((unsigned long*)tree)[1] == 0;
}

static double g_storage[4];

int main()
{
    typedef std::pair<const unsigned __int64, CGroupMemberData> TValue;
    typedef std::_Rb_tree<unsigned __int64, TValue, std::_Select1st<TValue>, std::less<unsigned __int64>, std::allocator<TValue> > TTree;
    memset(g_storage, 0xAB, sizeof g_storage);
    std::less<unsigned __int64> compare;
    std::allocator<TValue> allocator;
    TTree* tree = new (g_storage) TTree(compare, allocator);
    bool ok = tree == (TTree*)g_storage && tree->size() == 0 && IsEmptyTree(tree);
    printf(ok ? "LISTINIT_004dd487_PASS\n" : "LISTINIT_004dd487_FAIL\n");
    return ok ? 0 : 1;
}
