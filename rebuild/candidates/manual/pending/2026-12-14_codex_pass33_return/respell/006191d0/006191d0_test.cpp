#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
static unsigned drops, copies, assignments;
class CCharString {
public:
    unsigned key;
    CCharString(const CCharString&);
    ~CCharString();
    const CCharString& operator=(const CCharString&);
};
CCharString::CCharString(const CCharString& other) : key(other.key) { ++copies; }
CCharString::~CCharString() { ++drops; }
const CCharString& CCharString::operator=(const CCharString& other) { ++assignments; key=other.key;return *this; }
class C2DVector {public:float x,y;};
namespace std {
template<class K>struct less {};
template<class T>class allocator {};
template<class T>struct _Select1st {};
template<class T,class V>struct pair { T first; V second; pair():first(),second(){} };
template<class T,class A=allocator<T> > class vector {
public:
    unsigned data[3];
    vector& operator=(const vector&);
};
template<class K,class V,class Key,class Compare,class A> class _Rb_tree {
public:
    unsigned storage[3];
    _Rb_tree& operator=(const _Rb_tree&);
    ~_Rb_tree();
};
}
typedef std::pair<const CCharString,C2DVector> Entry;
typedef std::_Rb_tree<CCharString,Entry,std::_Select1st<Entry>,std::less<CCharString>,std::allocator<Entry> > Tree;
struct Node {unsigned red;Node* parent;Node* left;Node* right;unsigned key;unsigned coords[2];};
struct Layout {Node* head;unsigned size,compare;};
static Node* make(unsigned first,unsigned end,Node* parent)
{
    if (first==end) return 0;
    Node* v=static_cast<Node*>(malloc(sizeof(Node)));
    unsigned mid=(first+end)/2;
    v->parent=parent;v->red=mid&1;
    v->left=make(first,mid,v);v->right=make(mid+1,end,v);
    v->key=mid;v->coords[0]=mid*43;v->coords[1]=mid+102;
    return v;
}
static void prepare(Layout& v,unsigned n)
{
    v.size=n;
    Node* h=static_cast<Node*>(malloc(sizeof(Node)));
    v.head=h;h->red=0;
    h->parent=make(0,n,h);
    h->left=h->right=n?h->parent:h;
    if (n) {
        while(h->left->left) h->left=h->left->left;
        while(h->right->right) h->right=h->right->right;
    }
}
struct Ref {
    virtual ~Ref() {}
    virtual void Delete() const {++const_cast<Ref*>(this)->destroyed;}
    unsigned count,destroyed;
    Ref(unsigned n):count(n),destroyed(0) {}
};
class CRegion {
public:
    unsigned data[22];
    ~CRegion();
    CRegion& operator=(const CRegion&);
};

typedef std::pair<const long,CRegion> MapEntry;
static MapEntry* watched;
static unsigned deleted;
void operator delete(void* p)
{
    if (p==watched) { ++deleted; watched=0; }
    free(p);
}

#ifndef FABLE_TEST_WITH_REGION_OWNER
static void release(Node* v)
{
    if (!v) return;
    release(v->left);
    release(v->right);
    free(v);
    ++drops;
}
inline CRegion::~CRegion()
{
    assert(this==&watched->second);
    free(reinterpret_cast<void*>(data[0]));
    free(reinterpret_cast<void*>(data[3]));
    Ref* r=reinterpret_cast<Ref*>(data[9]);
    if (!--r->count) r->Delete();
    Layout& tree=*reinterpret_cast<Layout*>(data+14);
    release(tree.head->parent);
    free(tree.head);
    drops+=4;
}
#endif
int main()
{
    assert(sizeof(MapEntry)==92 && sizeof(CRegion)==88 && sizeof(Node)==28);
    for (unsigned seed=0;seed!=8192;++seed) {
        MapEntry* entry=new MapEntry;
        watched=entry;
        unsigned* a=entry->second.data;
        assert((char*)a==(char*)entry+4);
        memset(a,0,88);
        Ref before(1+seed%4);
        a[9]=reinterpret_cast<unsigned>(&before);
        prepare(*reinterpret_cast<Layout*>(a+14),seed%16);
        a[0]=reinterpret_cast<unsigned>(malloc(12));
        a[3]=reinterpret_cast<unsigned>(malloc(40));
        drops=deleted=0;
        delete entry;
        assert(!watched && deleted==1);
        assert(before.count==seed%4 && before.destroyed==unsigned(seed%4==0));
        assert(drops==seed%16+4);
    }
    puts("006191d0_TEST PASS 8192 map value deletions");
    return 0;
}
