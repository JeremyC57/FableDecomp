// Behaviour test of 0x00A96E40, the copy constructor of std::map<unsigned long, long>, run on the row's own object.
// The object calls malloc and the tree's _M_copy; the test defines _M_copy (it clones the nodes and records its two arguments) and checks the new header: its
// colour, the copied root under it, the first and the last node, the count. An empty source gives root 0 and a header that points to itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
namespace std {
template <class T> struct less { };
template <class T> class allocator { };
template <class A, class B> struct pair { A first; B second; };
template <class T> struct _Identity { };
template <class P> struct _Select1st { };
template <class V> struct _Rb_tree_node { bool color; _Rb_tree_node* parent; _Rb_tree_node* left; _Rb_tree_node* right; V value; };
template <class K, class V, class KoV, class C, class A> class _Rb_tree {
public:
    _Rb_tree_node<V>* header; unsigned int count;
private:
    _Rb_tree_node<V>* _M_copy(_Rb_tree_node<V>* x, _Rb_tree_node<V>* p);          // the row calls it; defined below
};
template <class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map {
public:
    map(const map& x);                                                            // the row
    _Rb_tree<K, pair<const K, T>, _Select1st<pair<const K, T> >, C, A> tree;
};
}
typedef std::pair<const unsigned long, long> Value;
typedef std::_Rb_tree_node<Value> Node;
typedef std::_Rb_tree<unsigned long, Value, std::_Select1st<Value>, std::less<unsigned long>, std::allocator<Value> > Tree;
typedef std::map<unsigned long, long> Container;

static int g_copies, g_clones, g_fail; static Node* g_from; static Node* g_under;
static void Check(bool ok, const char* what) { if (!ok) { ++g_fail; printf("FAIL %s\n", what); } }
static Node* Clone(Node* x, Node* parent)
{
    if (!x) return 0;
    Node* n = (Node*)malloc(sizeof(Node)); memcpy(n, x, sizeof(Node)); ++g_clones;
    n->parent = parent; n->left = Clone(x->left, n); n->right = Clone(x->right, n); return n;
}
template <> Node* Tree::_M_copy(Node* x, Node* p) { ++g_copies; g_from = x; g_under = p; return Clone(x, p); }

static Node* Make(long key, Node* l, Node* r)
{
    Node* n = (Node*)calloc(1, sizeof(Node)); n->color = true; *(long*)&n->value.first = key; n->value.second = -key; n->left = l; n->right = r;
    if (l) l->parent = n; if (r) r->parent = n; return n;
}
static void Case(Node* root, unsigned int count, long first, long last)
{
    Node* h = (Node*)calloc(1, sizeof(Node)); h->parent = root; h->left = h->right = (Node*)0x5A5A5A5A; if (root) root->parent = h;
    union { double align; char raw[sizeof(Tree) + 16]; } from, to; memset(&from, 0xC5, sizeof from); memset(&to, 0xC5, sizeof to);
    Tree& s = *(Tree*)from.raw; Tree& d = *(Tree*)to.raw; s.header = h; s.count = count; g_copies = g_clones = 0; g_from = g_under = 0;
    new (to.raw) Container(*(const Container*)from.raw);
    Check(d.header != h && d.count == count, "own header, the same count");
    Check(d.header->color == false, "the header is red");
    Check(s.header == h && s.count == count && h->parent == root, "the source is unchanged");
    Check((unsigned char)to.raw[12] == 0xC5 || sizeof(Tree) > 8, "nothing behind the object");
    if (!root) { Check(g_copies == 0 && d.header->parent == 0 && d.header->left == d.header && d.header->right == d.header, "empty source"); return; }
    Check(g_copies == 1 && g_from == root && g_under == d.header, "_M_copy(root of the source, new header)");
    Check(d.header->parent && d.header->parent != root && d.header->parent->parent == d.header, "root under the new header");
    Check(d.header->left->value.first == (unsigned long)first && d.header->right->value.first == (unsigned long)last, "first and last node");
    Check(d.header->left != root && d.header->right != root || count == 1, "the nodes are the copies");
}
int main()
{
    Case(0, 0, 0, 0);
    Case(Make(7, 0, 0), 1, 7, 7);
    Case(Make(50, Make(20, Make(10, 0, 0), Make(30, 0, 0)), Make(80, 0, Make(90, 0, 0))), 6, 10, 90);
    Case(Make(5, 0, Make(6, 0, Make(8, Make(7, 0, 0), 0))), 4, 5, 8);
    Case(Make(9, Make(3, 0, Make(4, 0, 0)), 0), 3, 3, 9);
    printf(g_fail ? "00a96e40_TEST FAIL\n" : "00a96e40_TEST PASS\n"); return g_fail != 0;
}
