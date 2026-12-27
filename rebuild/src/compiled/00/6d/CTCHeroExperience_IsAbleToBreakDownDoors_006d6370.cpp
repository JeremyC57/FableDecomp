// CTCHeroExperience::IsAbleToBreakDownDoors() const -- a creature that is no child, or any other thing
// Leaf: ?IsAbleToBreakDownDoors@CTCHeroExperience@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6370, 23 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThingCreatureBase::IsChild 0x00661F70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISCHILD
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_BREAKDOORS
#include "engine/CThingCreatureBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

bool CTCHeroExperience::IsAbleToBreakDownDoors() const
{
    const CThing& thing = GetParentThing();
    if (thing.GetTypeFlags() & 8)
        return !static_cast<const CThingCreatureBase&>(thing).IsChild();
    return true;
}
