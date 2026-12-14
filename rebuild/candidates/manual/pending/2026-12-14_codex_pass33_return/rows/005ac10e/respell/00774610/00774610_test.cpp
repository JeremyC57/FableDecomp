#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace std {
template<class T> class allocator {};
template<class K> struct less {};
template<class A,class B> struct pair { A first; B second; };
template<class T> struct _Select1st {};
struct _Rb_tree_node_base { unsigned colour; _Rb_tree_node_base *parent,*left,*right; };
template<class T> struct _Rb_tree_node : _Rb_tree_node_base { T data; };
template<class K,class V,class Select,class Compare,class Alloc> class _Rb_tree {
    void _M_erase(_Rb_tree_node<V>* node) {
        if (!node) return;
        _M_erase(static_cast<_Rb_tree_node<V>*>(node->left));
        _M_erase(static_cast<_Rb_tree_node<V>*>(node->right));
        free(node);
    }
public:
    _Rb_tree_node_base* head;
    unsigned count, compare;
    void exerciseErase() { _M_erase(0); }
};
template<class K,class V,class Compare=less<K>,class Alloc=allocator<pair<const K,V> > > class map {
public:
    typedef pair<const K,V> Item;
    typedef _Rb_tree_node<Item> Node;
    typedef _Rb_tree<K,Item,_Select1st<Item>,Compare,Alloc> Tree;
    Tree tree;
    map();
    ~map();
#ifdef FABLE_STOCK_TEST_REAL_OWNERS
    map(const map&);
    V& operator[](const K&);
#else
    map(const map& other) {
        tree.head=static_cast<_Rb_tree_node_base*>(calloc(1,sizeof(_Rb_tree_node_base)));
        tree.head->left=tree.head->right=tree.head;
        tree.count=tree.compare=0;
        for (const _Rb_tree_node_base* it=other.tree.head->left;it!=other.tree.head;it=it->right?it->right:other.tree.head) {
            const Node* n=static_cast<const Node*>(it);
            (*this)[n->data.first]=n->data.second;
        }
    }
    V& operator[](const K& key) {
        // Fixture copies and receives sorted unique keys.
        Node* last=static_cast<Node*>(tree.head->right);
        if (tree.count && last->data.first==key) return last->data.second;
        Node* n=static_cast<Node*>(calloc(1,sizeof(Node)));
        assert(!tree.count || last->data.first<key);
        const_cast<K&>(n->data.first)=key;
        n->parent=last;
        if (tree.count) last->right=n;
        else tree.head->left=tree.head->parent=n;
        tree.head->right=n;
        ++tree.count;
        return n->data.second;
    }
#endif
};
}
typedef std::map<long,long> ItemMap;
class CTCShop {public:const ItemMap GetStockList() const;};
struct ShopEntry : std::_Rb_tree_node_base {long type;float quantity,rest[6];};
struct ShopStorage {unsigned char unused[0x34];std::_Rb_tree_node_base* head;unsigned count,compare;};
static void check(const ItemMap& out,std::_Rb_tree_node_base* n,long& pos,long* keys,long* amounts) {
    if (!n) return;
    check(out,n->left,pos,keys,amounts);
    const ItemMap::Node* x=static_cast<const ItemMap::Node*>(n);
    assert(pos>=0 && (unsigned)pos<out.tree.count);
    assert(x->data.first==keys[pos] && x->data.second==amounts[pos]);++pos;
    check(out,n->right,pos,keys,amounts);
}
int main() {
    for (unsigned seed=0;seed<8192;++seed) {
        ShopStorage storage={0};std::_Rb_tree_node_base head={0};ShopEntry nodes[7];
        long keys[7],amounts[7];memset(nodes,0,sizeof nodes);storage.head=&head;head.left=head.right=&head;
        for (unsigned j=0;j<7;++j) {
            if (!(seed&(1U<<j)))continue;
            ShopEntry* n=nodes+j;const unsigned count=storage.count++;
            n->type=keys[count]=long(j)*11-23;
            const long integer=long((seed+j*5)%29)-14;
            const unsigned fraction=(seed+j)%4;
            amounts[count]=integer+(fraction!=0);
            n->quantity=float(integer)+float(fraction)*0.25f;
            n->parent=head.right;
            if (count)head.right->right=n;else head.left=head.parent=n;
            head.right=n;
        }
        const ItemMap result=reinterpret_cast<const CTCShop*>(&storage)->GetStockList();
        assert(result.tree.count==storage.count);long pos=0;
        check(result,result.tree.head->parent,pos,keys,amounts);assert(unsigned(pos)==storage.count);
#ifndef FABLE_STOCK_TEST_REAL_OWNERS
        const ItemMap copy(result);const_cast<ItemMap&>(copy).tree.exerciseErase();
#endif
    }
    puts("00774610_TEST PASS 8192 stock lists");
}
