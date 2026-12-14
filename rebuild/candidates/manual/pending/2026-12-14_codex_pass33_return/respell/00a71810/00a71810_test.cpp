#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;

#include <cassert>
#include <cstdio>
#include <cstring>

namespace std {
template<class I,class C> void FABLE_FASTCALL __insertion_sort(I,I,C);
template<class I,class V,class C> void FABLE_FASTCALL __linear_insert(I,I,V,C);
template<class I,class V,class C> void FABLE_FASTCALL __unguarded_linear_insert(I,V,C);
template<class I,class O,class D> O FABLE_FASTCALL __copy_backward(I,I,O,const random_access_iterator_tag&,D*);
}

// Immutable padded words replace the string allocator. Count and lifetime are fixture-owned.
#pragma pack(push,1)
struct Block {char* data;unsigned long length,capacity;unsigned char fast;long refs;};
#pragma pack(pop)
static char words[][16]={"","a","z","aa","az","za","zz","test","sett","test0","test1","test0000","test0001","\377","\200","test"};
static Block storage[16];
static CCharString keys[17];
inline CCharString::CCharString():PStringData(0) {}
inline CCharString::CCharString(const CCharString& rhs):PStringData(rhs.PStringData) {}
inline CCharString::~CCharString() {}
inline const CCharString& CCharString::operator=(const CCharString& rhs) {
    PStringData=rhs.PStringData;
    return *this;
}


// Isolate the ordering call in single-object tests. The multi-object link uses 009e6530.
inline bool CCharString::FastCompare(const CCharString& rhs) const {
    Block *x,*y;
    memcpy(&x,this,sizeof x);memcpy(&y,&rhs,sizeof y);
    if(x==y || !y)return false;
    if(!x)return true;
    if(x->length!=y->length)return x->length<y->length;
    for(unsigned i=0;i<x->length;i+=4) {
        unsigned a,b;
        memcpy(&a,x->data+i,4);memcpy(&b,y->data+i,4);
        if(a!=b)return a<b;
    }
    return false;
}

namespace std {
template<class I,class V,class C> void FABLE_FASTCALL __unguarded_linear_insert(I pos,V value,C less) {
    I target=pos;
    while(less(value,target[-1]))--target;
    while(pos!=target) { *pos=pos[-1];--pos; }
    *pos=value;
}
template void FABLE_FASTCALL __unguarded_linear_insert<Entry*,Entry,Compare>(Entry*,Entry,Compare);
}
static bool before(int x,int y) {
    if(x==y || y==16)return false;
    if(x==16)return true;
    unsigned length=storage[x].length;
    if(length!=storage[y].length)return length<storage[y].length;
    for(unsigned w=0;w<length;w+=4)
        for(int k=3;k>=0;--k) {
            unsigned char a=words[x][w+k],b=words[y][w+k];
            if(a!=b)return a<b;
        }
    return false;
}
static unsigned state=173;
static unsigned nextValue() {
    state=state*1664525u+1013904223u;
    return state>>8;
}
inline C3DDummyObject::C3DDummyObject() {}
static void payload(Entry& e,int i) {
    unsigned data[13];for(int j=0;j<13;++j)data[j]=0x3f000000u+i*13+j;
    memcpy(&e.second,data,sizeof data);
}
int main() {
    assert(sizeof(Entry)==56 && sizeof(Block)==sizeof(CCharStringData));
    for(int k=0;k<16;++k) {
        storage[k].data=words[k];storage[k].length=strlen(words[k]);storage[k].capacity=16;storage[k].refs=1;
        Block* p=&storage[k];memcpy(&keys[k],&p,sizeof p);
    }
    for(int x=0;x<17;++x)for(int y=0;y<17;++y)
        assert(keys[x].FastCompare(keys[y])==before(x,y));
    CCharString copy(keys[3]);assert(!memcmp(&copy,keys+3,sizeof copy));
    Entry initial[20],work[20];
    for(unsigned run=0;run<8192;++run) {
        int n=run%17,key[20],order[20];
        for(int i=0;i<20;++i) {
            key[i]=nextValue()%17;
            initial[i].first=keys[key[i]];
            payload(initial[i],i);
            work[i]=initial[i];order[i]=i;
        }
        for(int p=1;p<n;++p) {
            int pos=0;
            while(pos<p && !before(key[p],key[order[pos]]))++pos;
            memmove(order+pos+1,order+pos,(p-pos)*sizeof(int));
            order[pos]=p;
            
        }
        std::__insertion_sort(work,work+n,Compare());
        for(int j=0;j<20;++j)
            assert(!memcmp(work+j,initial+order[j],sizeof(Entry)));
    }
    puts("00a71810_TEST PASS 8192 stable payload and boundary cases");
    return 0;
}
