// Leaf: ?GetClosestPointToPos2D@CHitLocation@NHitLocations@@QBE?AVC3DVector@@ABV3@AAV3@@Z
// Leaf: ?GetClosestPointToPos2D@CHitLocation@NHitLocations@@QBE?AVC3DVector@@ABV3@AAV3@@Z
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NHitLocations_CHitLocation.h"

C3DVector NHitLocations::CHitLocation::GetClosestPointToPos2D(const C3DVector& position, C3DVector& direction) const
{
    return PDef->PhysicalPrimitive.PPrimitive->GetClosestPointToPos2D(*POwnerThing, position, direction);
}
