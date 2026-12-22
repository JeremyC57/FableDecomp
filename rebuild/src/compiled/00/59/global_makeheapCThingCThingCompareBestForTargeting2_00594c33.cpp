// std::__final_insertion_sort(first, last, comp) over pair<long, CDefPointer<const CContextSensitiveItemDef> >*
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0VCContextSensitivePriorityCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594C33, 68 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
// Callees: __insertion_sort 0x00594B59 (twice), __unguarded_insertion_sort_aux 0x00593E10.
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template void __fastcall std::__final_insertion_sort(CPriorityDefPair*, CPriorityDefPair*, CContextSensitivePriorityCompare);
