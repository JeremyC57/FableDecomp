// CTCGatherPointBuilding::IsPointInside(const C3DVector&) const -- asks the building
// Leaf: ?IsPointInside@CTCGatherPointBuilding@@MBE_NABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFD40, slot 28 of the class table 0x01242264.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointBuilding.h"
#include "engine/C3DVector.h"
#include "engine/CThingBuilding.h"

bool CTCGatherPointBuilding::IsPointInside(const C3DVector& point) const
{
    return POwner->IsPointInside(point);
}
