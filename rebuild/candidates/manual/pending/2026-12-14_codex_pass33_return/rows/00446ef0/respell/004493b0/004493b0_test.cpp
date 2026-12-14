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

static Entry* expectedFirst;static Entry* expectedLast;static unsigned phase,errors;
template<> inline void __fastcall std::__insertion_sort(Entry* first,Entry* last,Order){
    if(phase++ || first!=expectedFirst || last!=(expectedLast-expectedFirst>16?expectedFirst+16:expectedLast))++errors;
}
template<> inline void __fastcall std::__unguarded_insertion_sort_aux(Entry* first,Entry* last,Entry* tag,Order){
    if(phase++!=1 || first!=expectedFirst+16 || last!=expectedLast || tag)++errors;
}
int main(){
    Entry data[128];Order order;unsigned cases=0;expectedFirst=data;expectedLast=data+17;
    std::__insertion_sort(data,data+16,order);std::__unguarded_insertion_sort_aux(data+16,data+17,(Entry*)0,order);
    for(unsigned n=0;n<=96;++n)for(unsigned start=0;start<32;++start)for(unsigned repeat=0;repeat<4;++repeat){
        expectedFirst=data+start;expectedLast=expectedFirst+n;phase=0;
        std::__final_insertion_sort(expectedFirst,expectedLast,order);
        if(phase!=(n>16?2:1))++errors;++cases;
    }
    printf("004493b0_TEST %s %u insertion boundaries\n",errors?"FAIL":"PASS",cases);return errors!=0;
}
