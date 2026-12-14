#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <new>
static unsigned seen[64],used;
class CCharString {public: unsigned tag;explicit CCharString(unsigned s):tag(s) {} ~CCharString();};
inline CCharString::~CCharString() {assert(used<64);seen[used++]=tag;}
class C2DVector {public: float x,y;};
namespace std {
template<class A,class B> struct pair { A first;B second;pair(unsigned n):first(n){} };
template<class V>struct _Select1st {};
template<class K>struct less {};
template<class V>class allocator {};
struct _Rb_tree_node_base {bool red;_Rb_tree_node_base* parent;_Rb_tree_node_base* left;_Rb_tree_node_base* right;};
template<class V>struct _Rb_tree_node: _Rb_tree_node_base { V item;_Rb_tree_node(unsigned n):item(n){left=right=parent=0;} };
template<class K,class V,class KeyOfValue,class Compare,class Alloc>class _Rb_tree {
    unsigned storage[3];void _M_erase(_Rb_tree_node<V>*);
public: void eraseNodes(_Rb_tree_node<V>* n){_M_erase(n);}
};
}
typedef std::pair<const CCharString,C2DVector> Value;typedef std::_Rb_tree_node<Value> Node;
typedef std::_Rb_tree<CCharString,Value,std::_Select1st<Value>,std::less<CCharString>,std::allocator<Value> > Tree;
static void expected(Node* n,unsigned* plan,unsigned& count) {
    if(!n)return;
    expected(static_cast<Node*>(n->right),plan,count);plan[count++]=n->item.first.tag;expected(static_cast<Node*>(n->left),plan,count);
}
int main() {
    assert(sizeof(Node)==28);
    for(unsigned sample=0;sample<8192;++sample) {
        Tree tree;Node* byId[31];Node* root=0;unsigned count=sample%32;
        for(unsigned i=0;i<count;++i){
            void* raw=malloc(sizeof(Node));assert(raw);Node* node=new(raw)Node(i+1);
            if(!i)root=node;else{
                unsigned parent=(i-1)/2;bool right=((i&1)!=0)^((sample>>(parent%11))&1);
                if(right)byId[parent]->right=node;else byId[parent]->left=node;
                node->parent=byId[parent];
            }
            byId[i]=node;
        }
        unsigned plan[32],n=0;expected(root,plan,n);used=0;
        tree.eraseNodes(root);assert(used==count && used==n);
        for(unsigned i=0;i<n;++i)assert(seen[i]==plan[i]);
    }
    {CCharString local(32);used=0;}assert(used==1 && seen[0]==32);
    puts("005149b0_TEST PASS 8192 region exit trees and ordered key destruction");
}
