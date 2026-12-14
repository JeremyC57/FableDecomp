#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ??$__unguarded_partition@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef std::pair<EGameAction,CCountedPointer<const CInputTypeBase> > Entry;
typedef CKeyPairCompareLess<EGameAction,CCountedPointer<const CInputTypeBase> > Order;
namespace std {
template<class T>void __fastcall swap(T&,T&);
template<class I,class T,class C>I __fastcall __unguarded_partition(I first,I last,T pivot,C comp){
    for(;;){
        while(comp(*first,pivot))++first;
        --last;
        while(comp(pivot,*last))--last;
        if(!(first<last))return first;
        swap(*first,*last);
        ++first;
    }
}
}
template Entry* __fastcall std::__unguarded_partition(Entry*,Entry*,Entry,Order);
