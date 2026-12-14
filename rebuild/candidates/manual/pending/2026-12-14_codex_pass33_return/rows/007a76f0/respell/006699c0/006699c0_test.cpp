#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
namespace std {
template<class K,class V> struct pair { K first; V second; };
template<class P> struct _Select1st {};
template<class K> struct less {};
template<class V> class allocator {};
template<class V> struct _Const_traits {};
template<class V> struct TreeFixtureNode {
    bool color; TreeFixtureNode *parent,*left,*right; unsigned long key; long value;
};
template<class V,class Traits> struct _Rb_tree_iterator {
    TreeFixtureNode<V>* node;
    _Rb_tree_iterator(const _Rb_tree_iterator& rhs) : node(rhs.node) {}
};
template<class K,class V,class Select,class Compare,class Alloc> class _Rb_tree {
public:
    TreeFixtureNode<V>* header; unsigned long size; Compare comp;
    typedef _Rb_tree_iterator<V,_Const_traits<V> > const_iterator;
    const_iterator find(const K&) const;
};
}
typedef std::pair<const unsigned long,long> Value;
typedef std::_Rb_tree<unsigned long,Value,std::_Select1st<Value>,std::less<unsigned long>,std::allocator<Value> > Tree;
typedef std::TreeFixtureNode<Value> Node;
int main() {
    unsigned searches=0;
    for(unsigned seed=0;seed<256;++seed) {
        Node head={false,0,0,0,0,0},nodes[32]={0};
        Tree tree; tree.header=&head; tree.size=seed%32;
        for(unsigned i=0;i<tree.size;++i) {
            unsigned long key=((seed&4)?0x80000000ul:0ul)+((i*((seed%16)*2+1))%32)*2+1;
            Node& n=nodes[i];n.key=key;n.value=long(i*331+seed);
            Node* parent=&head;Node** slot=&head.parent;
            while(*slot) {parent=*slot;slot=(key<parent->key)?&parent->left:&parent->right;}
            *slot=&n;n.parent=parent;
        }
        for(unsigned j=0;j<131;++j) {
            unsigned long k=j<64?j:j<128?0x80000000ul+j-64:(j==128?0x7ffffffful:j==129?0xfffffffful:0xfffffffeul);
            Node* expected=&head;
            for(unsigned i=0;i<tree.size;++i)if(nodes[i].key==k)expected=&nodes[i];
            assert(tree.find(k).node==expected);++searches;
        }
    }
    std::printf("%u unsigned tree lookups passed\n006699c0_TEST PASS\n",searches);
}
