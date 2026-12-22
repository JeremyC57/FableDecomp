// std::pair<long, CDefPointer<const CContextSensitiveItemDef> >::pair(const pair& other) -- copy the priority and the def pointer, add-referencing the def
// Leaf: ??0?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592DFB, 26 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template CPriorityDefPair::pair(const CPriorityDefPair&);
