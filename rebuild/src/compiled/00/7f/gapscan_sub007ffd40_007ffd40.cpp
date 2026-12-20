// bool CTCGatherPointBuilding::IsPointInside(const C3DVector&) const -- whether the point lies inside the owning building (asks POwner)
// Leaf: ?IsPointInside@CTCGatherPointBuilding@@MBE_NABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFD40, `mov ecx,[ecx+1Ch] ; jmp 0x0082D000` (POwner, then CThingBuilding::IsPointInside).
// Name evidence: Ego_r.pdb 0x007F33D0 + FableWin.pdb 0x02667930 ?IsPointInside@CTCGatherPointBuilding@@MBE_NABVC3DVector@@@Z; the retail RTTI vftable of
//   CTCGatherPointBuilding (0x01242264) holds 0x007FFD40 at slot 28, CTCGatherPointBase's pure IsPointInside slot (engine/CTCGatherPointBase.h),
//   next to slot 29 0x007FFD50 = Ego_r's following CTCGatherPointBuilding::Init 0x007F33E0. Was the shared stand-in ?Run@T@@QAEXXZ (local
//   T / Sub models: group-1 collision).
// Class: no shared header models CTCGatherPointBuilding; a local declaration over the shared engine/CTCGatherPointBase.h with the Ego_r.pdb
//   member POwner (CThingBuilding*, Ego_r +0x20 = retail +0x1C with the 12-byte vector) and the PDB access (protected virtual const).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointBase.h"
#include "engine/C3DVector.h"
#include "engine/CThingBuilding.h"

class CTCGatherPointBuilding : public CTCGatherPointBase {
protected:
    virtual bool IsPointInside(const C3DVector& point) const;           // slot 28 0x007FFD40
    CThingBuilding* POwner;                                              // +0x1c
};

bool CTCGatherPointBuilding::IsPointInside(const C3DVector& point) const
{
    return POwner->IsPointInside(point);
}
