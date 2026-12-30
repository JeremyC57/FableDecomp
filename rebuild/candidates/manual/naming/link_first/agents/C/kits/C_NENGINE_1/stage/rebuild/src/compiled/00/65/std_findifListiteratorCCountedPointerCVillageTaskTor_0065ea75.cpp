// std::__find_if<list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask>(first, last, pred, const input_iterator_tag&) -- STLport 4.6: the first torch task the thing is involved with, or last
// Leaf: ??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@VCIsThingInvolvedWithTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@0@U10@0VCIsThingInvolvedWithTask@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065EA75, 97 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, the tag reference in edx, both iterators and
//   the 4-byte predicate by value on the stack); size TU with an ebp frame. Only caller: std::find_if 0x0065F943.
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskTorch> 0x0065DA52 (the argument of the predicate's
//   operator()), the task's virtual IsThingInvolvedWithTask (slot 5, +0x14), CCountedPointer<CVillageTaskBase>::ReleaseData 0x0065DA6B (its inline destructor).
// Shape: `while (first != last && !pred(*first)) ++first;`: the converted temporary lives only in the right operand of `&&`, hence the flag at [ebp-4].
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIsThingInvolvedWithTask.h"
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)
template std::list<CCountedPointer<CVillageTaskTorch> >::iterator FABLE_FASTCALL std::__find_if(std::list<CCountedPointer<CVillageTaskTorch> >::iterator, std::list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask, const std::input_iterator_tag&);
