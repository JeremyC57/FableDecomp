// Leaf: ??$sort@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@0V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef std::pair<EGameAction,CCountedPointer<const CInputTypeBase> > Entry;
typedef CKeyPairCompareLess<EGameAction,CCountedPointer<const CInputTypeBase> > Order;
template void __fastcall std::sort(Entry*,Entry*,Order);
