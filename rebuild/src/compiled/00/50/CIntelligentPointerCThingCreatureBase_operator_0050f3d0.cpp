// CIntelligentPointer<CThingCreatureBase>::operator= (retail 0x0050f3d0)
// Leaf: ??4?$CIntelligentPointer@VCThingBuilding@@@@QAEAAV0@ABV0@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// PLAN5 round 23 (agent B, kit P4B_R23B): the row-local CIntelligentPointer stand-in is retired. The row is
//   CIntelligentPointer<CThingBuilding>::operator= of the shared engine/CIntelligentPointer.h (retail branch, ASSIGN / ASSIGN_DIRECT:
//   SetPItem(other.GetPItem()); return *this;) by explicit instantiation, the spelling its retail binder takes (census pairs;
//   FableWin.pdb names ??4?$CIntelligentPointer@V<T>@@@@QAEAAV0@ABV0@@Z for this family). Leaf COMDAT equal to HEAD (26 bytes).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
template CIntelligentPointer<CThingBuilding>& CIntelligentPointer<CThingBuilding>::operator=(const CIntelligentPointer<CThingBuilding>&);
