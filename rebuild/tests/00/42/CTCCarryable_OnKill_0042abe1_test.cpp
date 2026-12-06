// Host model of 0x0042ABE1 std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::clear (STLport 4.6):
// when the node count is non-zero, erase the root's subtree (_M_erase 0x0042A1B6), then leftmost = header, root = 0, rightmost = header, count = 0.
#include <cstdio>
#include <cstdlib>
struct Node { bool color; Node* parent; Node* left; Node* right; };
static int g_erased = 0;
struct Tree {
    Node* header; unsigned long count;
    void M_erase(Node* x) { while (x) { M_erase(x->right); Node* y = x->left; ++g_erased; std::free(x); x = y; } }
    void clear() { if (count != 0) { M_erase(header->parent); header->left = header; header->parent = 0; header->right = header; count = 0; } }
};
static Node* mk(Node* l, Node* r) { Node* n = (Node*)std::calloc(1, sizeof(Node)); n->left = l; n->right = r; return n; }
int main() {
    Node h = {}; Tree t; t.header = &h; t.count = 3; h.parent = mk(mk(0, 0), mk(0, 0)); h.left = h.parent->left; h.right = h.parent->right;
    t.clear();
    bool ok = g_erased == 3 && t.count == 0 && h.parent == 0 && h.left == &h && h.right == &h;
    h.left = 0; t.clear();                       // empty tree: nothing is touched
    ok = ok && g_erased == 3 && h.left == 0;
    std::printf(ok ? "PASS_0042abe1\n" : "FAIL_0042abe1\n");
    return ok ? 0 : 1;
}
