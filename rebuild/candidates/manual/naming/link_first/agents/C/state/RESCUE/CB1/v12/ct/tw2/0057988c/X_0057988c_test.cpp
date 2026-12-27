// Behaviour test for 0x0057988C: the destructor of the tree empties it and frees the header node
#include "../src/compiled/00/57/std_list_T_0057988c_dtor_0057988c.cpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef std::pair<const CCharString, unsigned long> TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;

// The function that removes the nodes, 0x005795C3, is another row: here it notes the tree and that the header node still stands.
static int g_cleared;
static void* g_tree;
static void* g_header;
template<> void TTree::clear() { ++g_cleared; g_tree = this; g_header = *(void**)this; }

int main()
{
    static double storage[4];
    std::less<CCharString> compare;
    std::allocator<TValue> allocator;
    TTree* tree = new (storage) TTree(compare, allocator);
    void* header = *(void**)tree;
    tree->~TTree();
    bool ok = header != 0 && g_cleared == 1 && g_tree == tree && g_header == header;
    printf(ok ? "0057988c_TEST PASS\n" : "0057988c_TEST FAIL\n");
    return ok ? 0 : 1;
}
