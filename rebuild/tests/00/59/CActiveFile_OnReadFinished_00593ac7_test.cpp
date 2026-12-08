// Behaviour test for 0x00593AC7: the STLport map<long, NUISystem::CComponent*> tree's destructor. A three-node tree (root, left and
// right child) seeded under the header is destroyed: clear() releases the nodes (right subtree, root, left) and the base then frees the
// header node, last; an empty tree's destructor frees only its header. The shared stlport/fable_map.h bodies, as the row.
// Pass: 00593ac7_TEST PASS
#include <cstdio>
#include <stdlib.h>
#include <new>
static void* g_freed[16];
static int g_nfreed = 0;
extern "C" void test_free(void* p) { if (p && g_nfreed < 16) g_freed[g_nfreed++] = p; free(p); }
#define free test_free
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<const long, NUISystem::CComponent*> Pair;
typedef std::_Rb_tree<long, Pair, std::_Select1st<Pair>, std::less<long>, std::allocator<Pair> > Tree;
typedef std::_Rb_tree_node<Pair> Node;
struct Probe : Tree {
    Probe() : Tree(std::less<long>(), std::allocator<Pair>()) { }
    static Node* Make() { Node* n = (Node*)malloc(sizeof(Node)); n->_M_left = 0; n->_M_right = 0; n->_M_parent = 0; return n; }
    Node* root; Node* left; Node* right;
    void Seed()
    {
        root = Make(); left = Make(); right = Make();
        root->_M_left = left; root->_M_right = right; left->_M_parent = root; right->_M_parent = root;
        root->_M_parent = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = root;
        this->_M_header._M_data->_M_left = left;
        this->_M_header._M_data->_M_right = right;
        _M_node_count = 3;
    }
    void* Header() const { return this->_M_header._M_data; }
};
int main()
{
    static double buf[(sizeof(Probe) + sizeof(double) - 1) / sizeof(double)];
    Probe* tree = new (buf) Probe;
    tree->Seed();
    void* header = tree->Header(); void* r = tree->root; void* le = tree->left; void* ri = tree->right;
    if (tree->size() != 3) { std::printf("00593ac7_TEST FAIL\n"); return 1; }
    g_nfreed = 0;
    tree->~Probe();
    if (g_nfreed != 4 || g_freed[0] != ri || g_freed[1] != r || g_freed[2] != le || g_freed[3] != header) { std::printf("00593ac7_TEST FAIL\n"); return 1; }
    Probe* empty = new (buf) Probe;
    header = empty->Header();
    g_nfreed = 0;
    empty->~Probe();
    if (g_nfreed != 1 || g_freed[0] != header) { std::printf("00593ac7_TEST FAIL\n"); return 1; }
    std::printf("00593ac7_TEST PASS\n");
    return 0;
}
