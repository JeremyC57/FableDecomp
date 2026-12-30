// std::__adjust_heap of std::pair<EGameAction, CCountedPointer<const CInputTypeBase> >
// Leaf: ??$__adjust_heap@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@HU12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@HHU10@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x00448950
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > SElement;
typedef CKeyPairCompareLess<EGameAction, CCountedPointer<const CInputTypeBase> > SCompare;
template void __fastcall std::__adjust_heap(SElement*, int, int, SElement, SCompare);
