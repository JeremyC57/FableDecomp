#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
static unsigned drops, copies, assignments, arrays;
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
template<class T,class V>struct pair { T first; V second; };
template<class T,class A=allocator<T> > class vector {
public:
    unsigned data[3];
    vector& operator=(const vector&);
};
template<> vector<long>& vector<long>::operator=(const vector<long>& value)
{
    ++arrays;
    memcpy(data,value.data,12);
    return *this;
}
template<class K,class V,class Key,class Compare,class A> class _Rb_tree {
public:
    unsigned storage[3];
    _Rb_tree& operator=(const _Rb_tree&);
    ~_Rb_tree();
};
}
typedef std::pair<const CCharString,C2DVector> Entry;
typedef std::_Rb_tree<CCharString,Entry,std::_Select1st<Entry>,std::less<CCharString>,std::allocator<Entry> > Tree;
struct Node {bool red;Node* parent;Node* left;Node* right;unsigned key;unsigned coords[2];};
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
static void release(Node* v)
{
    if (!v) return;
    release(v->left);release(v->right);
    free(v);
}
static void compare(const Node* a,const Node* b,const Node* p)
{
    if (!a) {assert(!b);return;}
    assert(b && b!=a && b->parent==p && b->key==a->key && b->red==a->red);
    assert(!memcmp(a->coords,b->coords,8));
    compare(a->left,b->left,b);compare(a->right,b->right,b);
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
int main()
{
    assert(sizeof(Node)==28 && sizeof(Tree)==12 && sizeof(CRegion)==88);
    for (unsigned seed=0;seed!=8192;++seed) {
        unsigned a[22]={0},b[22]={0};
        Layout& left=*reinterpret_cast<Layout*>(a+14);
        Layout& right=*reinterpret_cast<Layout*>(b+14);
        unsigned old=seed%16, n=(seed/9)%12;
        Ref before(1+seed%4),after(2);
        bool keep=(seed&4)!=0;
        a[9]=reinterpret_cast<unsigned>(&before);
        b[9]=reinterpret_cast<unsigned>(keep?&before:&after);
        for (unsigned k=6;k<22;++k)
            if (k!=9 && (k<14 || k>16)) b[k]=seed*33+k;
        prepare(left,old);
        Node* head=left.head;
        drops=copies=assignments=arrays=0;
        prepare(right,n);

        CRegion& target=*reinterpret_cast<CRegion*>(a);
        CRegion& source=*reinterpret_cast<CRegion*>(b);
        assert(&(target=source)==&target);
        assert(assignments==4 && arrays==2);
        assert(before.count==seed%4+unsigned(keep) && before.destroyed==unsigned(!keep && seed%4==0));
        assert(after.count==(keep?2u:3u));
        assert(!memcmp(a,b,56) && !memcmp(a+17,b+17,19));

        assert(copies==n && left.head==head && left.size==right.size);
        compare(right.head->parent,head->parent,head);
        if (n) assert(head->left->key==0 && head->right->key==n-1);
        else assert(head->left==head && head->right==head);
        release(right.head->parent);free(right.head);
        release(head->parent);free(head);

        assert(drops==old+0);
    }
    puts("00519b80_TEST PASS 8192 region state and exit-tree cases");
}
