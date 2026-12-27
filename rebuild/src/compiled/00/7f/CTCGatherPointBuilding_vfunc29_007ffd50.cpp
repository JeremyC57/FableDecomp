// CTCGatherPointBuilding::Init() -- the building is the thing itself
// Leaf: ?Init@CTCGatherPointBuilding@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFD50, slot 29 of the class table 0x01242264.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCGatherPointBuilding.h"

void CTCGatherPointBuilding::Init()
{
    POwner = static_cast<const CThingBuilding*>(ParentThing);
}
