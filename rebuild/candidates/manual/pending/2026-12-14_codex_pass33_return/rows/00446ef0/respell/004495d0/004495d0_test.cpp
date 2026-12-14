#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
enum EGameAction{ ACTION_ZERO };
class CInputTypeBase;
template<class T>class CCountedPointer{public:T* value;void* token;};
namespace std{
template<class K,class V>struct pair{K first;V second;};
template<class I,class C>void __fastcall sort(I,I,C);
template<class I,class T,class S,class C>void __fastcall __introsort_loop(I,I,T*,S,C);
template<class I,class C>void __fastcall __final_insertion_sort(I,I,C);
}
template<class K,class V>class CKeyPairCompareLess{};
typedef CCountedPointer<const CInputTypeBase> Ptr;
typedef std::pair<EGameAction,Ptr> Entry;
typedef CKeyPairCompareLess<EGameAction,Ptr> Order;
static Entry* expectedFirst;static Entry* expectedLast;static int depth,step,errors;
template<> inline void __fastcall std::__introsort_loop(Entry* first,Entry* last,Entry* type,int limit,Order){
    if(first!=expectedFirst || last!=expectedLast || type || limit!=depth || step)++errors;++step;
}
template<> inline void __fastcall std::__final_insertion_sort(Entry* first,Entry* last,Order){
    if(first!=expectedFirst || last!=expectedLast || step!=1)++errors;++step;
    for(Entry* i=first;i!=last;++i){Entry v=*i;Entry* j=i;while(j>first && (j-1)->first>v.first){*j=j[-1];--j;}*j=v;}
}
int main(){
    Entry input[40],expected[40];Order o;unsigned cases=0;
    expectedFirst=expectedLast=input;std::__introsort_loop(input,input,(Entry*)0,0,o);std::__final_insertion_sort(input,input,o);
    for(unsigned seed=0;seed<64;++seed)for(unsigned n=0;n<=32;++n)for(unsigned start=0;start<8;++start){
        for(unsigned i=0;i<40;++i){input[i].first=static_cast<EGameAction>((i*7+seed*5)%19);input[i].second.value=0;input[i].second.token=input+i;}
        memcpy(expected,input,sizeof(input));for(unsigned i=start;i<start+n;++i)for(unsigned j=i;j>start && expected[j-1].first>expected[j].first;--j){Entry e=expected[j];expected[j]=expected[j-1];expected[j-1]=e;}
        expectedFirst=input+start;expectedLast=expectedFirst+n;depth=0;for(unsigned i=n;i>1;i>>=1)depth+=2;step=0;
        std::sort(expectedFirst,expectedLast,o);
        if(step!=(n?2:0) || memcmp(expected,input,sizeof(input)))++errors;++cases;
    }
    printf("004495d0_TEST %s %u depth and range cases\n",errors?"FAIL":"PASS",cases);return errors!=0;
}
