// Behaviour test for 0x004A9CB0: the STLport set<long> tree's _M_erase (reached through clear()). A four-node tree (root; left child with
// its own right child; right child) seeded under the header is released: every node is freed (right subtree first, then each node before
// its left subtree), the header relinks to itself with no root and the count is zero; a second clear of the empty tree frees nothing.
// The shared stlport/fable_map.h bodies, as the row.
// Pass: 004a9cb0_TEST PASS
#include <cstdio>
#include <stdlib.h>
#include <new>
static void* g_freed[16];
static int g_nfreed = 0;
extern "C" void test_free(void* p) { if (p && g_nfreed < 16) g_freed[g_nfreed++] = p; free(p); }
#define free test_free
#include "stlport/fable_map.h"
typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > Tree;
typedef std::_Rb_tree_node<long> Node;
struct Probe : Tree {
    Probe() : Tree(std::less<long>(), std::allocator<long>()) { }
    static Node* Make() { Node* n = (Node*)malloc(sizeof(Node)); n->_M_left = 0; n->_M_right = 0; n->_M_parent = 0; return n; }
    Node* root; Node* left; Node* leftRight; Node* right;
    void Seed()
    {
        root = Make(); left = Make(); leftRight = Make(); right = Make();
        root->_M_left = left; root->_M_right = right; left->_M_parent = root; right->_M_parent = root;
        left->_M_right = leftRight; leftRight->_M_parent = left;
        root->_M_parent = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = root;
        this->_M_header._M_data->_M_left = left;
        this->_M_header._M_data->_M_right = right;
        _M_node_count = 4;
    }
    bool Empty() const
    {
        return _M_node_count == 0 && this->_M_header._M_data->_M_parent == 0 &&
               this->_M_header._M_data->_M_left == this->_M_header._M_data &&
               this->_M_header._M_data->_M_right == this->_M_header._M_data;
    }
};
int main()
{
    static double buf[(sizeof(Probe) + sizeof(double) - 1) / sizeof(double)];
    Probe* tree = new (buf) Probe;
    tree->Seed();
    g_nfreed = 0;
    tree->clear();
    if (g_nfreed != 4 || g_freed[0] != tree->right || g_freed[1] != tree->root || g_freed[2] != tree->leftRight || g_freed[3] != tree->left) { std::printf("004a9cb0_TEST FAIL\n"); return 1; }
    if (!tree->Empty()) { std::printf("004a9cb0_TEST FAIL\n"); return 1; }
    g_nfreed = 0;
    tree->clear();
    if (g_nfreed != 0 || !tree->Empty()) { std::printf("004a9cb0_TEST FAIL\n"); return 1; }
    std::printf("004a9cb0_TEST PASS\n");
    return 0;
}
