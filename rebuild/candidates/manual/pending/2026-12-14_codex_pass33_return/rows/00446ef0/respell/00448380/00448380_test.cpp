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
namespace std {template<class A,class B>struct pair{A first;B second;pair& operator=(const pair&);};template<class T> void __fastcall swap(T&,T&);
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
int main(){unsigned cases=0;for(unsigned seed=0;seed<128;++seed)for(unsigned left=0;left<16;++left)for(unsigned right=0;right<16;++right){
    prepare(16,seed);expected[left]=right;Entry& out=data[left].operator=(data[right]);if(&out!=data+left)++errors;verify(16);++cases;
 }printf("00448380_TEST %s %u counted pair assignments\n",errors?"FAIL":"PASS",cases);return errors!=0;}
