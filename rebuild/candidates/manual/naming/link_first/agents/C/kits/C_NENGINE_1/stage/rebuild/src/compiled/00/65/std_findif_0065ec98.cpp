// std::__find_if<list<CCountedPointer<CVillageTaskCarryCrate> >::iterator, CIsTask>(first, last, pred, const input_iterator_tag&) -- STLport 4.6: the first task the predicate accepts, or last
// Leaf: ??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@VCIsTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@0@U10@0VCIsTask@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065EC98, 90 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, the tag reference in edx, both iterators and
//   the 4-byte CIsTask by value on the stack); size TU with an ebp frame.
// Identity: its only caller is the find_if 0x0065FAB2, called only by CTCVillage::RemoveThingFromTask<CVillageTaskCarryCrate> 0x00660D49, which works on
//   CTCVillage::CrateTasks (retail +0x60).
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskCarryCrate> 0x0065DB8E (the argument of CIsTask's operator()),
//   CCountedPointer<CVillageTaskBase>::ReleaseData 0x0065DA6B (its inline destructor).
// Shape: `while (first != last && !pred(*first)) ++first;`: the converted temporary lives only in the right operand of `&&`, hence the flag at [ebp-4].
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIsTask.h"
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#include "engine/CVillageTaskCarryCrate.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)
template std::list<CCountedPointer<CVillageTaskCarryCrate> >::iterator FABLE_FASTCALL std::__find_if(std::list<CCountedPointer<CVillageTaskCarryCrate> >::iterator, std::list<CCountedPointer<CVillageTaskCarryCrate> >::iterator, CIsTask, const std::input_iterator_tag&);
