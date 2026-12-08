// Behaviour test for 0x004292C0 std::_Rb_global<bool>::_M_increment (STLport in-order successor), through the shared stlport/fable_map.h.
// Tree: header H (parent = root B, left = A, right = C), B with children A (left) and C (right). Successors: A -> B (up from a left child),
// B -> C (leftmost of the right subtree), C -> H (past the rightmost node: the header is end()).
#include <cstdio>
#include "stlport/fable_map.h"
typedef std::_Rb_tree_node_base Node;
static void Link(Node& n, Node* parent, Node* left, Node* right) { n._M_color = false; n._M_parent = parent; n._M_left = left; n._M_right = right; }
int main()
{
    Node h, a, b, c;
    Link(h, &b, &a, &c);
    Link(b, &h, &a, &c);
    Link(a, &b, 0, 0);
    Link(c, &b, 0, 0);
    if (std::_Rb_global<bool>::_M_increment(&a) != &b) { std::printf("004292c0_TEST FAIL a\n"); return 1; }
    if (std::_Rb_global<bool>::_M_increment(&b) != &c) { std::printf("004292c0_TEST FAIL b\n"); return 1; }
    if (std::_Rb_global<bool>::_M_increment(&c) != &h) { std::printf("004292c0_TEST FAIL c\n"); return 1; }
    std::printf("CMemoryAllocatorVariableSize_004292c0_TEST PASS\n");   // the catalog PassPattern (unchanged)
    return 0;
}
