// std::list<CCountedPointer<CVillageTaskTorch> >::remove_if<CIsTask>(CIsTask pred) -- STLport 4.6: erase every task the predicate matches
// Leaf: ??$remove_if@VCIsTask@@@?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAEXVCIsTask@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660240, 88 bytes, thiscall, `ret 4`; size TU with an ebp frame.
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskTorch> 0x0065DA52, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTaskTorch> >::erase(iterator) 0x00660117.
// Shape: _list.c remove_if; each element is converted into a temporary, compared (`sete` into a frame byte) and released; erase's iterator is built
//   in its argument slot.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#include "engine/CIsTask.h"
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
extern template std::list<CCountedPointer<CVillageTaskTorch> >::iterator std::list<CCountedPointer<CVillageTaskTorch> >::erase(std::list<CCountedPointer<CVillageTaskTorch> >::iterator);   // 0x00660117, called out of line
#pragma optimize("s", on)
template void std::list<CCountedPointer<CVillageTaskTorch> >::remove_if(CIsTask);
