#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ??$__adjust_heap@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@HU12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@HHU10@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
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
template<class I,class N,class T,class C>void __fastcall __push_heap(I,N,N,T,C);
template<class I,class N,class T,class C>void __fastcall __adjust_heap(I first,N hole,N length,T value,C comp){
    const N top=hole;
    N child=2*hole+2;
    while(child<length){
        if(comp(*(first+child),*(first+child-1)))--child;
        *(first+hole)=*(first+child);hole=child;child=2*(child+1);
    }
    if(child==length){*(first+hole)=*(first+child-1);hole=child-1;}
    __push_heap(first,hole,top,value,comp);
}
}
template void __fastcall std::__adjust_heap(Entry*,int,int,Entry,Order);
