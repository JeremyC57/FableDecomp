// Host model of 0x0042A1B6 std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::_M_erase (STLport 4.6):
// erase the right subtree, take the left child, free the node (the CUIState value is trivially destroyed), continue left.
#include <cstdio>
#include <cstdlib>
struct Node { bool color; Node* parent; Node* left; Node* right; unsigned long key; char state[0x24]; };   // node 0x38 bytes on x86
static int g_freed = 0;
static void FreeNode(Node* n) { ++g_freed; std::free(n); }
struct Tree { void M_erase(Node* x) { while (x) { M_erase(x->right); Node* y = x->left; FreeNode(x); x = y; } } };
static Node* mk(Node* l, Node* r) { Node* n = (Node*)std::calloc(1, sizeof(Node)); n->left = l; n->right = r; return n; }
int main() {
    Tree t;
    Node* root = mk(mk(mk(0, 0), mk(0, 0)), mk(0, mk(mk(0, 0), 0)));   // 7 nodes
    t.M_erase(root);
    bool ok = g_freed == 7;
    t.M_erase(0);
    ok = ok && g_freed == 7;
    std::printf(ok ? "PASS_0042a1b6\n" : "FAIL_0042a1b6\n");
    return ok ? 0 : 1;
}
