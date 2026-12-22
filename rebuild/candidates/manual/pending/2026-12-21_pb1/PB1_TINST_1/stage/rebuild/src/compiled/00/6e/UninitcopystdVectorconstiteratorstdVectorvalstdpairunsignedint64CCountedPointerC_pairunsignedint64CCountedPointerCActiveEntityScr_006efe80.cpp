// Leaf: ??$__uninitialized_copy@PBV?$CCountedPointer@VCCombatSequenceBase@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCCombatSequenceBase@@@@PBV1@0PAV1@ABU__false_type@0@@Z
// Name fix (PB1, kit PB1_TINST_1): self respelt from ?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z to ??$__uninitialized_copy@PBV?$CCount
//   edPointer@VCCombatSequenceBase@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCCombatSequenceBase@@@@PBV1@0PAV1@ABU__false_type@0@@Z, the
//   STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names
//   line), which the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit
//   instantiation (grade MATCH at HEAD probe); the row-local model is retired.
// _Uninit_copy<pair<u64-ish 8B stride, refcounted 2nd dword>>. __fastcall first=ecx,last=edx,
// dest+tag on stack (ret 8). base /O2 /Oy (no pragma). family len50 x31 (template 004477c0).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_COMBAT_SEQUENCE_SELECTION_PASS27
#include "engine/CCombatSequenceBase.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x006EFE80 is.
template CCountedPointer<CCombatSequenceBase>* __fastcall std::__uninitialized_copy<CCountedPointer<CCombatSequenceBase> const*, CCountedPointer<CCombatSequenceBase>*>(CCountedPointer<CCombatSequenceBase> const*, CCountedPointer<CCombatSequenceBase> const*, CCountedPointer<CCombatSequenceBase>*, std::__false_type const&);
