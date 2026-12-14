#define CHECK_COPY 0
#define CHECK_BOUND 0
#define CHECK_INSERT 0
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>

struct Counted { void** table; unsigned references; };
class CEnginePrimitiveHandle {
public:
    void** table;
    Counted* data;
    CEnginePrimitiveHandle(const CEnginePrimitiveHandle&);
};
namespace std {
template<class T> class allocator {};
template<class T> struct less {};
template<class T> struct _Select1st {};
template<class T> struct _Nonconst_traits {};
template<class T,class U> struct pair { T first; U second; };
struct _Rb_tree_node_base { unsigned color; _Rb_tree_node_base *parent,*left,*right; };
template<class V> struct _Rb_tree_node : _Rb_tree_node_base { V value; };
template<class V,class Traits> struct _Rb_tree_iterator {
    _Rb_tree_node_base* node;
    _Rb_tree_iterator(_Rb_tree_node_base* value):node(value){}
    _Rb_tree_iterator(const _Rb_tree_iterator& other):node(other.node){}
};
template<class K,class V,class Key,class C,class A> class _Rb_tree {
    _Rb_tree_node_base* _M_lower_bound(const K&) const;
public:
    _Rb_tree_node_base* header;
    unsigned count;
    unsigned compare;
    typedef _Rb_tree_iterator<V,_Nonconst_traits<V> > Iter;
    _Rb_tree_node_base* bound(const K& key)const{return _M_lower_bound(key);}
    Iter insert_unique(Iter position,const V& value);
};
template<class K,class V,class C=less<K>,class A=allocator<pair<const K,V> > > class map {
public:
    typedef pair<const K,V> Value;
    typedef _Rb_tree<K,Value,_Select1st<Value>,C,A> Tree;
    typedef typename Tree::Iter Iter;
    Tree tree;
    V& operator[](const K&);
    Iter insert(Iter,const Value&);
};
}
typedef std::map<long,CEnginePrimitiveHandle> HandleMap;
struct RawNode { unsigned color;std::_Rb_tree_node_base *parent,*left,*right;long key;void** table;Counted* data; };
static RawNode storage[32];
static unsigned used;
static std::_Rb_tree_node_base* nodeAt(RawNode* p) {return reinterpret_cast<std::_Rb_tree_node_base*>(p);}
static RawNode* record(std::_Rb_tree_node_base* p) {return reinterpret_cast<RawNode*>(p);}
static std::_Rb_tree_node_base* install(HandleMap::Tree& tree,long key,void** table,Counted* data) {
    std::_Rb_tree_node_base **slot=&tree.header->parent,*parent=tree.header;
    while(*slot){ parent=*slot;RawNode* n=record(parent);if(key==n->key)return parent;slot=key<n->key?&n->left:&n->right;}
    assert(used<32);RawNode& next=storage[used++];memset(&next,0,sizeof next);next.parent=parent;next.key=key;next.table=table;next.data=data;*slot=nodeAt(&next);++tree.count;return *slot;
}
#if !CHECK_COPY && !CHECK_BOUND
namespace std {
template<class K,class V,class S,class C,class A>
typename _Rb_tree<K,V,S,C,A>::Iter _Rb_tree<K,V,S,C,A>::insert_unique(Iter,const V& value) {
    return Iter(install(*reinterpret_cast<HandleMap::Tree*>(this),value.first,value.second.table,value.second.data));
}
template HandleMap::Iter HandleMap::Tree::insert_unique(HandleMap::Iter,const HandleMap::Value&);
}
#endif
#if CHECK_COPY
static unsigned deletes,notifications;
static void __fastcall destroy(Counted*,void*){++deletes;}
static void __fastcall lastHandle(Counted*,void*,const CEnginePrimitiveHandle& h){assert(h.data);++notifications;}
static void copyCase(unsigned i){
    void* slots[4]={0,(void*)&destroy,0,(void*)&lastHandle};
    Counted value={slots,i%3};unsigned refs=value.references;
    struct HandleBits {void** table;Counted* data;} source={0,(i&4)?&value:0};
    unsigned target[2];const CEnginePrimitiveHandle& original=*reinterpret_cast<const CEnginePrimitiveHandle*>(&source);
    CEnginePrimitiveHandle* copy=new(target) CEnginePrimitiveHandle(original);
    assert(copy->table && copy->data==source.data && value.references==refs+!!source.data);
    typedef void* (__fastcall *DeleteHandle)(CEnginePrimitiveHandle*,void*,unsigned);
    deletes=notifications=0;reinterpret_cast<DeleteHandle>(copy->table[0])(copy,0,0);
    assert(value.references==refs && deletes==unsigned(source.data && !refs) && notifications==deletes);
}
#endif
int main(){
    assert(sizeof(RawNode)==28 && sizeof(CEnginePrimitiveHandle)==8);
    for(unsigned i=0;i<8192;++i) {
#if CHECK_COPY
        copyCase(i);
#else
        RawNode head={0};HandleMap map;map.tree.header=nodeAt(&head);map.tree.count=0;map.tree.compare=0;used=0;
        unsigned n=i%16;long keys[32];for(unsigned j=0;j<n;++j){keys[j]=long((j*11)%17)*2-16;install(map.tree,keys[j],0,0);}
        long key=long((i/5)%44)-22;std::_Rb_tree_node_base* expected=nodeAt(&head);
        for(unsigned j=0;j<n;++j)if(storage[j].key>=key && (expected==nodeAt(&head) || storage[j].key<record(expected)->key))expected=nodeAt(&storage[j]);
#if CHECK_BOUND
        assert(map.tree.bound(key)==expected);
#elif CHECK_INSERT
        struct ValueBits {long key;void** table;Counted* data;} value={key,0,0};
        HandleMap::Iter found=map.insert(HandleMap::Iter(expected),*reinterpret_cast<HandleMap::Value*>(&value));
        assert(record(found.node)->key==key && map.insert(found,*reinterpret_cast<HandleMap::Value*>(&value)).node==found.node);
#else
        bool present=expected!=nodeAt(&head)&&record(expected)->key==key;
        CEnginePrimitiveHandle& h=map[key];
        assert(!h.data && map.tree.count==n+!present);
        if(present)assert(&h==reinterpret_cast<CEnginePrimitiveHandle*>(&record(expected)->table));
        Counted initial={0,3};h.data=&initial;assert(&map[key]==&h && map[key].data==&initial && initial.references==3);
#endif
#endif
    }
    puts("005bbfd6_TEST PASS 8192 primitive handle and ordered map cases");
}
