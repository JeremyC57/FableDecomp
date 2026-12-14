#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ??$__push_heap@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@HU12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@HHU10@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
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
template<class I,class N,class T,class C>void __fastcall __push_heap(I first,N hole,N top,T value,C comp) {
    N parent=(hole-1)/2;
    while(hole>top && comp(*(first+parent),value)){
        *(first+hole)=*(first+parent);hole=parent;parent=(hole-1)/2;
    }
    *(first+hole)=value;
}
}
template void __fastcall std::__push_heap(Entry*,int,int,Entry,Order);
