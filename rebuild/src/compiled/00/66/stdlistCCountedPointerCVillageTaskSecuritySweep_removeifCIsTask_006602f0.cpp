// std::list<CCountedPointer<CVillageTaskSecuritySweep> >::remove_if<CIsTask>(CIsTask pred) -- STLport 4.6: erase every task the predicate matches
// Leaf: ??$remove_if@VCIsTask@@@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAEXVCIsTask@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006602F0, 88 bytes, thiscall, `ret 4`; size TU with an ebp frame.
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskSecuritySweep> 0x0065DB75, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTaskSecuritySweep> >::erase(iterator) 0x006601BF.
// Shape: _list.c remove_if; each element is converted into a temporary, compared (`sete` into a frame byte) and released; erase's iterator is built
//   in its argument slot.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#include "engine/CIsTask.h"
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CVillageTaskSecuritySweep.h"
extern template std::list<CCountedPointer<CVillageTaskSecuritySweep> >::iterator std::list<CCountedPointer<CVillageTaskSecuritySweep> >::erase(std::list<CCountedPointer<CVillageTaskSecuritySweep> >::iterator);   // 0x006601BF, called out of line
#pragma optimize("s", on)
template void std::list<CCountedPointer<CVillageTaskSecuritySweep> >::remove_if(CIsTask);
