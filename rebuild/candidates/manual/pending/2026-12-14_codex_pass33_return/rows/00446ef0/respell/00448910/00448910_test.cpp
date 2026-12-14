#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
enum EGameAction {ACTION_ZERO};
class CInputTypeBase{};
template<class T>class CCountedPointer {public:T* value;unsigned* count;
 CCountedPointer():value(0),count(0){} CCountedPointer(const CCountedPointer& p):value(p.value),count(p.count){if(count)++*count;}
 ~CCountedPointer(){if(count)--*count;}
};
template<class K,class V>class CKeyPairCompareLess{};
namespace std {template<class A,class B>struct pair{A first;B second;};
template<class I,class C>void __fastcall __final_insertion_sort(I,I,C);
template<class I,class C>void __fastcall __insertion_sort(I,I,C);
template<class I,class T,class C>void __fastcall __unguarded_insertion_sort_aux(I,I,T*,C);
template<class I,class T,class C>void __fastcall __unguarded_linear_insert(I,T,C);
}
typedef CCountedPointer<const CInputTypeBase> Ptr;typedef std::pair<EGameAction,Ptr> Entry;typedef CKeyPairCompareLess<EGameAction,Ptr> Order;

static Entry* nextEntry;static unsigned errors,visits;
template<> inline void __fastcall std::__unguarded_linear_insert(Entry* at,Entry val,Order){
    if(at!=nextEntry++ || at->first!=val.first || at->second.value!=val.second.value || at->second.count!=val.second.count)++errors;
    if(val.second.count && *val.second.count!=9)++errors;++visits;
}
int main(){
    Entry values[96];CInputTypeBase objects[96];unsigned refs[96];Order order;unsigned cases=0;
    nextEntry=values;std::__unguarded_linear_insert(values,*values,order);visits=0;
    for(unsigned seed=0;seed<23;++seed)for(unsigned n=0;n<=64;++n)for(unsigned start=0;start<23;++start){
        for(unsigned i=0;i<96;++i){values[i].first=static_cast<EGameAction>((i+seed)%9);values[i].second.value=objects+i;
            refs[i]=8;values[i].second.count=(i+seed)%3?refs+i:0;}
        nextEntry=values+start;visits=0;
        std::__unguarded_insertion_sort_aux(values+start,values+start+n,(Entry*)0,order);
        if(visits!=n || nextEntry!=values+start+n)++errors;
        for(unsigned j=0;j<96;++j)if(refs[j]!=8)++errors;++cases;
    }
    for(unsigned i=0;i<96;++i)values[i].second.count=0;
    printf("00448910_TEST %s %u counted-element insertion ranges\n",errors?"FAIL":"PASS",cases);return errors!=0;
}
