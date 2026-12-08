// Behaviour test for 0x00592bce: the STLport map<long, NUISystem::CComponent*> tree's _M_erase (through clear()). A three-node tree (root, left and
// right child) seeded under the header is released: the header relinks to itself with no root and the count is zero; a second clear
// of the empty tree changes nothing. The shared stlport/fable_map.h bodies, as the row.
#include <cstdio>
#include <stdlib.h>
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<const long, NUISystem::CComponent*> Pair;
typedef std::_Rb_tree<long, Pair, std::_Select1st<Pair>, std::less<long>, std::allocator<Pair> > Tree;
typedef std::_Rb_tree_node<Pair> Node;
struct Probe : Tree {
    Probe() : Tree(std::less<long>(), std::allocator<Pair>()) { }
    static Node* Make() { Node* n = (Node*)malloc(sizeof(Node)); n->_M_left = 0; n->_M_right = 0; n->_M_parent = 0; return n; }
    void Seed()
    {
        Node* root = Make(); Node* left = Make(); Node* right = Make();
        root->_M_left = left; root->_M_right = right; left->_M_parent = root; right->_M_parent = root;
        root->_M_parent = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = root;
        this->_M_header._M_data->_M_left = left;
        this->_M_header._M_data->_M_right = right;
        _M_node_count = 3;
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
    Probe* tree = new Probe;
    tree->Seed();
    if (tree->size() != 3) { std::printf("00592bce_TEST FAIL\n"); return 1; }
    tree->clear();
    if (!tree->Empty()) { std::printf("00592bce_TEST FAIL\n"); return 1; }
    tree->clear();
    if (!tree->Empty()) { std::printf("00592bce_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_00592bce_TEST PASS\n");
    return 0;
}
