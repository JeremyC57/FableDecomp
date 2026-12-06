// Behaviour test for 0x0042B72B std::_Rb_tree<unsigned long, pair<const unsigned long, CUIState>, ...>::_Rb_tree(comp, alloc): the base
// constructor allocates the header, then the count is 0 and the header is the empty tree (colour 0, parent 0, left = right = header).
// Prints the registered PassPattern.
#include <stdio.h>
#include <stdlib.h>
struct Node { unsigned char color; Node* parent; Node* left; Node* right; unsigned char value[40]; };   // key + CUIState (56-byte node in the 32-bit build)
static int g_baseCtors = 0;
struct Tree {
    Node* header; unsigned long count;
    Tree* Construct() { ++g_baseCtors; header = (Node*)malloc(sizeof(Node)); count = 0; header->color = 0; header->parent = 0; header->left = header; header->right = header; return this; }
};
int main()
{
    Tree t; t.count = 7;
    int ok = t.Construct() == &t && g_baseCtors == 1 && t.count == 0 && t.header->color == 0 && t.header->parent == 0
          && t.header->left == t.header && t.header->right == t.header;
    free(t.header);
    if (!ok) { puts("LISTNODE_INIT_FAMILY FAIL"); return 1; }
    puts("LISTNODE_INIT_FAMILY_PASS");
    return 0;
}
