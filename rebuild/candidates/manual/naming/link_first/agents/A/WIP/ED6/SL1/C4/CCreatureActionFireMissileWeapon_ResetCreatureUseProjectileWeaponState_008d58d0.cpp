// 008d58d0 CCreatureAction_FireMissileWeapon::ResetCreatureUseProjectileWeaponState
// Flags: /Gr
// Leaf: ?ResetCreatureUseProjectileWeaponState@CCreatureAction_FireMissileWeapon@@AAEXXZ
#define FABLE_RETAIL_CTCWEAPON_GETMISSILELOADCARRYSLOT
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
// 008d5aa0 CCreatureAction_FireMissileWeapon::PerformAction
// Flags: /Gr
// Leaf: ?PerformAction@CCreatureAction_FireMissileWeapon@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_SETLOADED
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#define FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISABLETOBEDEFLECTED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCMultiArrow.h"
#include "engine/CTCSolidToThing.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CTCAnimatingObject.h"
#define FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31
#include "engine/CCreatureAction_FireMissileWeapon.h"
#include "engine/CWorld.h"

#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "engine/CTCHeroRangedAttacks.h"
void CCreatureAction_FireMissileWeapon::ResetCreatureUseProjectileWeaponState()
{
    if (IS_THING_ALIVE(PCreature)) {
        {
        CThing* pmissile=0;
        CThing* pweapon;
        long def_index;
        ReleaseMissile(&pmissile,&pweapon,def_index);
        }
        CTCHeroRangedAttacks* ptc_hero_ranged_attacks;
        if (PCreature->GetTC(&ptc_hero_ranged_attacks))
            ptc_hero_ranged_attacks->CancelAimingWeapon();
    }
}
