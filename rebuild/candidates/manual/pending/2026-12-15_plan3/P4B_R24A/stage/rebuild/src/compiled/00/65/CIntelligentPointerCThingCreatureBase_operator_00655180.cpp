// CIntelligentPointer<const CThingPhysical>::operator= (the row is one of 24 byte-identical instance bodies)
// Leaf: ??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z
// Smart-pointer copy assignment: SetPItem(rhs->GetPItem()); return this;
// PLAN5 round 23 (agent B, kit P4B_R23B): the row-local CIntelligentPointer stand-in is retired. The row is
//   CIntelligentPointer<CThingPhysical>::operator= of the shared engine/CIntelligentPointer.h (retail branch, ASSIGN / ASSIGN_DIRECT:
//   SetPItem(other.GetPItem()); return *this;) by explicit instantiation, the spelling its retail binder takes (census pairs;
//   FableWin.pdb names ??4?$CIntelligentPointer@V<T>@@@@QAEAAV0@ABV0@@Z for this family). Leaf COMDAT equal to HEAD (26 bytes).
// PLAN6 (producer P3, kit P4B_R24A, correction of P4B_R23B): T is const CThingPhysical. The retail binder 0x006463FF assigns
//   CQuestInfoElementBar::PThing, which Ego_r.pdb lays out as CIntelligentPointer<CThingPhysical const> (+61); FableWin.pdb names
//   ??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z. Leaf COMDAT equal to HEAD (26 bytes).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "engine/CIntelligentPointer.h"
class CThingPhysical;
template CIntelligentPointer<const CThingPhysical>& CIntelligentPointer<const CThingPhysical>::operator=(const CIntelligentPointer<const CThingPhysical>&);
