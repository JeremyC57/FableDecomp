// Leaf: ?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z
// CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute at 0x007E7310.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(
    const CScriptThing& thing, EScriptEntityMoveType move_type, bool wait, bool avoid_dynamic_obstacles)
{
    if (!PImp.IsNull())
        PImp->FollowPreCalculatedRoute(thing, move_type, wait, avoid_dynamic_obstacles);
}
