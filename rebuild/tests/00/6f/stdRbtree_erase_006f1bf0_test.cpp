// Links the row object: _Rb_tree::erase(first, last) of map<unsigned __int64, CThingCreatureBase*>: the whole range empties the tree at once, another range goes node by node in order.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class CThingCreatureBase;
namespace std {
template<class A, class B> struct pair;
template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class T> struct _Nonconst_traits;
struct _Rb_tree_node_base { bool color; _Rb_tree_node_base *parent, *left, *right; };
template<class D> class _Rb_global { public: static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost); };
template<class V, class T> struct _Rb_tree_iterator { _Rb_tree_node_base* node; _Rb_tree_iterator(_Rb_tree_node_base* n) : node(n) { } _Rb_tree_iterator(const _Rb_tree_iterator& o) : node(o.node) { } };
template<class K, class V, class S, class C, class A> class _Rb_tree { public: typedef _Rb_tree_iterator<V, _Nonconst_traits<V> > iterator; void erase(iterator first, iterator last); };
}
typedef std::_Rb_tree_node_base Node; typedef std::pair<const unsigned __int64, CThingCreatureBase*> Value;
typedef std::_Rb_tree<unsigned __int64, Value, std::_Select1st<Value>, std::less<unsigned __int64>, std::allocator<Value> > Tree;
static Node* g_head; static Node* g_seen[16]; static int g_n, g_bad;
// Takes the node out as a list step does (the test keeps every node without a left child, so the right one follows it).
template<> Node* __cdecl std::_Rb_global<bool>::_Rebalance_for_erase(Node* z, Node*& root, Node*& leftmost, Node*& rightmost)
{
    if (&root != &g_head->parent || &leftmost != &g_head->left || &rightmost != &g_head->right) ++g_bad;
    g_seen[g_n++] = z; Node* next = z->right;
    if (root == z) root = next ? next : 0; else z->parent->right = next;
    if (next) next->parent = z->parent;
    if (leftmost == z) leftmost = next ? next : g_head;
    if (rightmost == z) rightmost = z->parent;
    return z;
}
struct TreeWords { Node* head; unsigned long count, compare; };
static Node* g_nodes[8]; static TreeWords g_tree;
static void Fill(int n)
{   // a chain to the right: 0, 1, 2 ..
    static Node head; g_head = &head; memset(&head, 0, sizeof head); g_n = 0; g_tree.head = &head; g_tree.count = n; g_tree.compare = 5; Node* before = &head;
    for (int i = 0; i < n; ++i) { Node* p = g_nodes[i] = (Node*)malloc(32); memset(p, 0, 32); p->parent = before; if (i) before->right = p; else head.parent = p; before = p; }
    head.left = n ? g_nodes[0] : &head; head.right = n ? g_nodes[n - 1] : &head;
}
static void Erase(int a, int b, int n) { ((Tree*)&g_tree)->erase(Tree::iterator(a < n ? g_nodes[a] : g_head), Tree::iterator(b < n ? g_nodes[b] : g_head)); }
#define CHECK(x) if (!(x)) { printf("006f1bf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    int n, a, b, i;
    for (n = 1; n <= 6; ++n) for (a = 0; a <= n; ++a) for (b = a; b <= n; ++b) {
        Fill(n); Erase(a, b, n);
        if (a == 0 && b == n) { CHECK(g_n == 0 && g_tree.count == 0 && g_head->parent == 0 && g_head->left == g_head && g_head->right == g_head) continue; }
        CHECK(g_n == b - a && g_tree.count == (unsigned long)(n - (b - a)))
        for (i = a; i < b; ++i) CHECK(g_seen[i - a] == g_nodes[i])
        CHECK(g_head->left == (a == 0 ? g_nodes[b] : g_nodes[0]))
    }
    Fill(0); Node other; g_head->parent = &other; Erase(0, 0, 0); CHECK(g_n == 0 && g_tree.count == 0 && g_head->left == g_head && g_head->right == g_head && g_head->parent == &other)      // an empty tree is not touched
    // a left subtree: the step from a node to the leftmost one of its right side, and up again
    Fill(3); g_nodes[0]->right = g_nodes[2]; g_nodes[2]->parent = g_nodes[0]; g_nodes[2]->left = g_nodes[1]; g_nodes[1]->parent = g_nodes[2]; g_nodes[1]->right = 0; g_nodes[2]->right = 0;
    g_head->right = g_nodes[2]; Node* third = g_nodes[2]; Node* second = g_nodes[1]; ((Tree*)&g_tree)->erase(Tree::iterator(g_nodes[0]), Tree::iterator(second));
    CHECK(g_n == 1 && g_seen[0] == g_nodes[0] && g_tree.count == 2)
    third->parent = g_head; second->parent = third; second->right = 0; third->left = second; g_head->parent = third; g_n = 0;
    ((Tree*)&g_tree)->erase(Tree::iterator(second), Tree::iterator(third)); CHECK(g_n == 1 && g_seen[0] == second && g_tree.count == 1 && g_bad == 0)
    // two steps down to the left, and the last step from the root to the end
    Fill(4); Node *a0 = g_nodes[0], *a1 = g_nodes[1], *a2 = g_nodes[2], *a3 = g_nodes[3];
    a0->right = a3; a3->parent = a0; a3->left = a2; a3->right = 0; a2->parent = a3; a2->left = a1; a2->right = 0; a1->parent = a2; a1->right = 0;
    ((Tree*)&g_tree)->erase(Tree::iterator(a0), Tree::iterator(a1)); CHECK(g_n == 1 && g_seen[0] == a0 && g_tree.count == 3)
    Fill(2); Node *low = g_nodes[0], *top = g_nodes[1]; g_head->parent = top; g_head->left = low; g_head->right = top; top->parent = g_head; top->left = low; low->parent = top; low->right = 0;
    ((Tree*)&g_tree)->erase(Tree::iterator(top), Tree::iterator(g_head)); CHECK(g_n == 1 && g_seen[0] == top && g_tree.count == 1 && g_head->left == low && g_bad == 0)
    printf("006f1bf0_TEST PASS\n");
    return 0;
}
