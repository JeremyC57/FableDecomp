#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
// Leaf: ?GetValidTeleportPos@CTCAssassinRush@@AAE?AVC3DVector@@PBVCTCPhysicsBase@@@Z
#define FABLE_RETAIL_ASSASSIN_RUSH_TELEPORT_PASS32
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_LOCALS_XYZ
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_BULLETTIME_PASS23
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_SETSLOWDOWN
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEIGHTZBELOW
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_C2DCOORDI
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONGENERICRESPONSETOEXPLOSION
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CCLASS_GETTYPE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_NORMALISE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/ECombatAnimationHandedness.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CRightHandedSet.h"
#include "engine/CAnimationEntry.h"
#include "engine/GFCos.h"
#include <math.h>
#include "engine/C2DCoordI.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/GFSqr.h"
#include "stlport/fable_algorithm.h"
#include "engine/CSpecialAbilitiesAssassinRushDef.h"
#include "engine/CTCAssassinRush.h"
#include "engine/CThingAICreature.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFCos.h"

C3DVector CTCAssassinRush::GetValidTeleportPos(const CTCPhysicsBase* ptc_creature_physics)
{
    CThingCreatureBase* target = GFDebugDynamicCast(&*CollidedThing, (CThingCreatureBase*)0);
    const CWorldMap& worldmap = GetWorld().PeekWorldMap();
    float creature_safe_radius = PDef->SafeCollideRadiusPercentage * ptc_creature_physics->Radius;
    if (creature_safe_radius < 1.0f)
        creature_safe_radius = 1.0f;
    float distance_away_from_target_to_get = PDef->DistanceAwayFromtargetToAssassinRushTo + target->GetPhysicsTC()->GetRadius() + ptc_creature_physics->GetRadius();
    C3DVector target_pos = target->GetPos();
    C3DVector facing_vec = target->GetPhysicsTC()->GetFacingVector();
    facing_vec *= distance_away_from_target_to_get;
    C3DVector teleport_pos = target_pos - facing_vec;
    float distance_away_from_target_to_get_increment = distance_away_from_target_to_get;
    const int MAX_ITERATIONS = 10;
    int cur_iteration = 0;
    C3DVector default_teleport_pos = GetParentThing().GetPos();
    const float ANGLE_INCREMENT = 1.0f / 36.0f;
    float angle = 0.0f;
    while (!IsValidTeleportPos(target_pos, teleport_pos, worldmap, ptc_creature_physics, creature_safe_radius)) {
        angle += ANGLE_INCREMENT;
        if (angle >= 1.0f) {
            angle = 0.0f;
            distance_away_from_target_to_get += distance_away_from_target_to_get_increment;
        }
        C3DVector facing_vector = -target->GetPhysicsTC()->GetFacingVector();
        facing_vector.RotateXY(angle);
        teleport_pos = target->GetPos() + facing_vector * distance_away_from_target_to_get;
        if (++cur_iteration > MAX_ITERATIONS) {
            teleport_pos = default_teleport_pos;
            break;
        }
    }
    teleport_pos.Z = target->GetHeightZBelowAt(teleport_pos, false, true);
    return teleport_pos;
}
