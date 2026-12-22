// std::__pop_heap_aux(first, last, T*, comp) over pair<long, CDefPointer<const CContextSensitiveItemDef> >*
// Leaf: ??$__pop_heap_aux@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@U12@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@00VCContextSensitivePriorityCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059474E, 38 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
// Callees: the pair copy constructor 0x00592DFB (by-value argument), __pop_heap 0x005946B2.
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template void __fastcall std::__pop_heap_aux(CPriorityDefPair*, CPriorityDefPair*, CPriorityDefPair*, CContextSensitivePriorityCompare);
