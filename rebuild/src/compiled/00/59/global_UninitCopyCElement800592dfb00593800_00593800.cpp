// std::__uninitialized_copy(first, last, result, const __false_type&) over pair<long, CDefPointer<const CContextSensitiveItemDef> >*
// Leaf: ??$__uninitialized_copy@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593800, 43 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template CPriorityDefPair* __fastcall std::__uninitialized_copy(CPriorityDefPair*, CPriorityDefPair*, CPriorityDefPair*, const std::__false_type&);
