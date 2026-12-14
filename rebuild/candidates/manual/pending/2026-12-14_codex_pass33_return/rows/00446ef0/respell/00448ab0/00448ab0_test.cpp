#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
enum EGameAction{ACTION_ZERO};class CInputTypeBase{};
template<class T>class CCountedPointer {public:T* data;unsigned* info;
 CCountedPointer():data(0),info(0){} CCountedPointer(const CCountedPointer& rhs):data(rhs.data),info(rhs.info){if(info)++*info;}
 ~CCountedPointer(){if(info)--*info;}
 CCountedPointer& operator=(const CCountedPointer& rhs){if(info!=rhs.info){if(info)--*info;data=rhs.data;info=rhs.info;if(info)++*info;}return *this;}
};
template<class A,class B>class CKeyPairCompareLess{};
namespace std {template<class A,class B>struct pair{A first;B second;};template<class T> void __fastcall swap(T&,T&);
template<class I,class T,class C>I __fastcall __unguarded_partition(I,I,T,C);
template<class I,class D,class T,class C>void __fastcall __adjust_heap(I,D,D,T,C);
template<class I,class D,class T,class C>void __fastcall __push_heap(I,D,D,T,C);}
typedef CCountedPointer<const CInputTypeBase> Ptr;typedef std::pair<EGameAction,Ptr> Entry;typedef CKeyPairCompareLess<EGameAction,Ptr> Order;
static unsigned refs[64],errors;static CInputTypeBase objects[64];static Entry data[64];static int key[64],expected[64];
static void prepare(unsigned n,unsigned seed){
    for(unsigned i=0;i<n;++i){key[i]=int((i*19+(seed^(i*i)))%37)-16;expected[i]=i;refs[i]=4;
        data[i].first=static_cast<EGameAction>(key[i]);data[i].second.data=objects+i;data[i].second.info=refs+i;}
}
static void verify(unsigned n){
    unsigned counts[64]={0};
    for(unsigned i=0;i<n;++i){unsigned id=expected[i];++counts[id];if(data[i].first!=key[id] || data[i].second.data!=objects+id || data[i].second.info!=refs+id)++errors;}
    for(unsigned j=0;j<n;++j){if(refs[j]!=3+counts[j])++errors;data[j].second.info=0;}
}
template<> inline void __fastcall std::swap(Entry& a,Entry& b){Entry copy=a;a=b;b=copy;}
int main(){unsigned cases=0;Order order;std::swap(data[0],data[1]);
 for(unsigned seed=0;seed<47;++seed)for(unsigned n=3;n<=40;++n)for(unsigned pivot=0;pivot<n;++pivot){
    prepare(n,seed);unsigned first=0,last=n;const int pk=key[pivot];for(;;){while(key[expected[first]]<pk)++first;--last;while(pk<key[expected[last]])--last;if(first>=last)break;unsigned it=expected[first];expected[first]=expected[last];expected[last]=it;++first;}
    Entry* cut=std::__unguarded_partition(data,data+n,data[pivot],order);if(cut!=data+first)++errors;verify(n);++cases;
 }printf("00448ab0_TEST %s %u pivot partitions\n",errors?"FAIL":"PASS",cases);return errors!=0;}
