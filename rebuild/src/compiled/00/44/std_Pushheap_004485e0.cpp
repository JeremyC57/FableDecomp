// 004485e0 std::_Push_heap
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Spellings unified: own ??$_Push_heap@U?$pair@HU?$CCountedPointer@UCFaction@std@@@std@@@std@@UCKeyPairCompareLess@2@@std@@YIXPAU?$pair@HU?$CCountedPointer@UCFaction@std@@@std@@@0@HHU10@UCKeyPairCompareLess@0@@Z -> ??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@std@@@std@@@std@@UCKeyPairCompareLess@2@@std@@YIXPAU?$pair@HV?$CCountedPointer@UCFaction@std@@@std@@@0@HHU10@UCKeyPairCompareLess@0@@Z
// Layout: 12-byte keyed counted pointer; count+0, callback+4, Data+8; oracle signed key comparison.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/004485e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ??$__push_heap@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@HU12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@HHU10@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
// Descriptive: The typed STLport instantiation from the shared headers matches all 246 native bytes. Callers 00448950 and the native sort integration exercise this specialization. (basis one-source:caller; Codex pass 33 DESCRIPTIVE.tsv)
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
