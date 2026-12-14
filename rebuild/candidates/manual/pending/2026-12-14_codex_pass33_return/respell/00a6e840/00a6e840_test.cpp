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
        int gap=1+run%3;
        Entry* start=std::__copy_backward(work,work+n,work+n+gap,std::random_access_iterator_tag(),(int*)0);
        assert(start==work+gap);
        for(int p=0;p<n;++p)order[p+gap]=p;
        for(int j=0;j<20;++j)
            assert(!memcmp(work+j,initial+order[j],sizeof(Entry)));
    }
    puts("00a6e840_TEST PASS 8192 stable payload and boundary cases");
    return 0;
}
