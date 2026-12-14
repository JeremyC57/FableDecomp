#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cassert>
namespace std {
template<class T> class allocator {};
template<class K,class V> struct pair {K first;V second;};
template<class T> struct less {};
template<class T> struct _Select1st {};
struct _Rb_tree_node_base {
    unsigned colour;
    _Rb_tree_node_base *parent,*left,*right;
};
template<class K,class V,class S,class C,class A> class _Rb_tree {
    _Rb_tree_node_base* _M_lower_bound(const K&) const;
public:
    _Rb_tree_node_base* header;
    unsigned size;
    C compare;
    _Rb_tree_node_base* lower(K value) const {return _M_lower_bound(value);}
};
}
typedef std::pair<const long,long> Entry;
typedef std::_Rb_tree<long,Entry,std::_Select1st<Entry>,std::less<long>,std::allocator<Entry> > StockTree;
struct Node : std::_Rb_tree_node_base {long key,value;};
int main() {
    for(unsigned seed=0;seed<8192;++seed) {
        Node nodes[15],header;
        header.parent=0;header.left=header.right=&header;
        StockTree tree;tree.header=&header;tree.size=seed%16;
        for(unsigned i=0;i<tree.size;++i) {
            Node& n=nodes[i];n.colour=1;n.key=long((i*7+seed/5)%17)*3-24;n.value=i;
            n.left=n.right=0;n.parent=&header;
            std::_Rb_tree_node_base** slot=&header.parent;
            while(*slot) {
                n.parent=*slot;
                slot=n.key<static_cast<Node*>(*slot)->key?&(*slot)->left:&(*slot)->right;
            }
            *slot=&n;
            if(header.left==&header || n.key<static_cast<Node*>(header.left)->key)header.left=&n;
            if(header.right==&header || n.key>static_cast<Node*>(header.right)->key)header.right=&n;
        }
        long probe=long(seed*31%67)-33;Node* expected=&header;
        for(unsigned i=0;i<tree.size;++i)if(nodes[i].key>=probe && (expected==&header || nodes[i].key<expected->key))expected=nodes+i;
        assert(tree.lower(probe)==expected);
    }
    puts("005b1dd9_TEST PASS 8192 signed keys, misses, empty trees and ordered bounds");
}
