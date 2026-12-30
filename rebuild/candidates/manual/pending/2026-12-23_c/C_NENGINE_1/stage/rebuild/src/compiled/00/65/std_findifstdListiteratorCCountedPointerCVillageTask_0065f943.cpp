// std::find_if<list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask>(first, last, pred) -- STLport 4.6 _algo.h: forwards to the input-iterator __find_if 0x0065EA75 with an iterator-category tag
// Leaf: ??$find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@VCIsThingInvolvedWithTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@0@U10@0VCIsThingInvolvedWithTask@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F943, 42 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, both iterators and the 4-byte predicate by
//   value on the stack); the tag lives in the high byte of the predicate's slot (`lea edx,[ebp+13h]`); frame-pointer size TU.
// Identity: called by CTCVillage::IsThingInTaskList<CVillageTaskTorch> 0x0065FF5E and CTCVillage::IsTaskTaken<CVillageTaskTorch> 0x0065FF8E.
// Name: STLport's _List_iterator<T, _Nonconst_traits<T> > on the element and predicate that Ego_r.pdb and FableWin.pdb name; in no PDB.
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
extern template std::list<CCountedPointer<CVillageTaskTorch> >::iterator FABLE_FASTCALL std::__find_if(std::list<CCountedPointer<CVillageTaskTorch> >::iterator, std::list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask, const std::input_iterator_tag&);   // 0x0065EA75, called out of line
#pragma optimize("y", off)
#pragma optimize("s", on)
template std::list<CCountedPointer<CVillageTaskTorch> >::iterator FABLE_FASTCALL std::find_if(std::list<CCountedPointer<CVillageTaskTorch> >::iterator, std::list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask);
