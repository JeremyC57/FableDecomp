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
static void oraclePush(int hole,int top,int value){int parent=(hole-1)/2;while(hole>top && key[expected[parent]]<key[value]){expected[hole]=expected[parent];hole=parent;parent=(hole-1)/2;}expected[hole]=value;}
template<> inline void __fastcall std::__push_heap(Entry* first,int hole,int top,Entry value,Order){
    int parent=(hole-1)/2;while(hole>top && first[parent].first<value.first){first[hole]=first[parent];hole=parent;parent=(hole-1)/2;}first[hole]=value;
}
int main(){unsigned cases=0;Order order;prepare(1,0);std::__push_heap(data,0,0,data[0],order);verify(1);
 for(unsigned seed=0;seed<63;++seed)for(int n=1;n<=45;++n)for(int h=0;h<n;++h){
    prepare(n,seed);const int value=(seed+h)%n;int hole=h;
    int child=2*(hole+1);while(child<n){if(key[expected[child]]<key[expected[child-1]])--child;expected[hole]=expected[child];hole=child;child=2*(hole+1);}
    if(child==n){expected[hole]=expected[child-1];hole=child-1;}oraclePush(hole,h,value);
    std::__adjust_heap(data,h,n,data[value],order);
    verify(n);++cases;
 }printf("00448950_TEST %s %u heap adjustments\n",errors?"FAIL":"PASS",cases);return errors!=0;}
