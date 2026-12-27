// Behaviour test for 0x004E4082: the default constructor of the map makes an empty tree
#include "../src/compiled/00/4e/global_CopyBackBufferToTexture_004e4082.cpp"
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
    typedef std::map<unsigned __int64, CGroupMemberData, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, CGroupMemberData> > > TMap;
    memset(g_storage, 0xAB, sizeof g_storage);
    TMap* members = new (g_storage) TMap;
    bool ok = members == (TMap*)g_storage && IsEmptyTree(members);
    printf(ok ? "PARITY_OK_004e4082\n" : "PARITY_FAIL_004e4082\n");
    return ok ? 0 : 1;
}
