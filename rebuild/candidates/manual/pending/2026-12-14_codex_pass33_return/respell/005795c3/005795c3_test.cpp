#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
static unsigned drops;
class CCharString {
public:
    unsigned key;
    ~CCharString();
};
CCharString::~CCharString() { ++drops; }
namespace std {
template<class K>struct less {};
template<class T>class allocator {};
template<class T>struct _Select1st {};
template<class T,class V>struct pair { T first; V second; };
template<class K,class V,class Key,class Compare,class A> class _Rb_tree {
public:
    void clear();
};
}
typedef std::pair<const CCharString,unsigned long> Entry;
typedef std::_Rb_tree<CCharString,Entry,std::_Select1st<Entry>,std::less<CCharString>,std::allocator<Entry> > Tree;
struct Node { bool red; Node* parent;Node* left;Node* right;unsigned key,handle; };
struct Layout {Node* head;unsigned size,compare;};
static Node* make(unsigned first,unsigned end,Node* parent)
{
    if(first==end) return 0;
    unsigned mid=(first+end)/2;
    Node* p=static_cast<Node*>(malloc(sizeof(Node)));
    p->parent=parent;p->red=(mid&1)!=0;p->key=mid;p->handle=mid*21;
    p->left=make(first,mid,p);p->right=make(mid+1,end,p);
    return p;
}
static void prepare(Layout& tree,Node& header,unsigned n)
{
    tree.head=&header;tree.size=n;tree.compare=713;
    header.parent=make(0,n,&header);header.left=header.right=&header;
    if(n) {
        header.left=header.right=header.parent;
        while(header.left->left) header.left=header.left->left;
        while(header.right->right) header.right=header.right->right;
    }
}
static void empty(const Layout& tree,Node& header,unsigned count)
{
    assert(tree.head==&header && tree.size==0 && tree.compare==713);
    assert(!header.parent && header.left==&header && header.right==&header && drops==count);
}

int main()
{
    for(unsigned i=0;i<8192;++i) {
        unsigned n=i%113;
        Layout tree;Node header;
        prepare(tree,header,n);drops=0;
        reinterpret_cast<Tree*>(&tree)->clear();
        empty(tree,header,n);
        reinterpret_cast<Tree*>(&tree)->clear();
        empty(tree,header,n);
    }
    puts("005795c3_TEST PASS 8192 tree clear, erase and reuse cases");
    return 0;
}
