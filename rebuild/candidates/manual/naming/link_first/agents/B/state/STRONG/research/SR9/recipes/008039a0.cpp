// Leaf: ?IsTargetedThingInRange@CTCTargetingPlayer@@UBE_NK@Z
#define FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CTARGETINGDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_ISTARGETEDTHINGINRANGE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTargetingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/NPlayerTargeting.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCCarrying.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CTCTargetingPlayer.h"

bool CTCTargetingPlayer::IsTargetedThingInRange(unsigned long targeting_types) const
{
    if (!GetPTargetedThing())
        return false;
    const CTCTargeted* targeted;
    GetPTargetedThing()->PeekTC(TCI_TARGETED, &targeted);
    if (!(targeted->GetTargetingFlags() & targeting_types))
        return false;
    if (targeting_types != 2 && PeekWorld().PeekMyPlayer()->ZTargeting)
        return true;
    const CTCCarrying* carrying;
    CDefPointer<const CTargetingDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    ParentThing->PeekTC(TCI_CARRYING, &carrying);
    float range = GetTargetingRangeForTargetType(targeting_types, *def, *ParentThing, carrying->GetThingInPrimarySlot());
    const CThing* owner = ParentThing;
    const C3DVector& target_pos = GetPTargetedThing()->GetPos();
    const C3DVector& owner_pos = owner->GetPos();
    C3DVector offset(owner_pos.X - target_pos.X, owner_pos.Y - target_pos.Y, owner_pos.Z - target_pos.Z);
    bool in_range = offset.Y * offset.Y + offset.X * offset.X + offset.Z * offset.Z <= range * range;
    return in_range;
}
