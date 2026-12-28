// CAIStateGroup_VersusScorpionKing::IsRunnable() -- runnable against a living enemy of the creature group 0x80000: keeps the "ARENA_CentrePoint" thing (or the enemy when there is none) as the arena centre, draws the circling direction by lot (more than 50 of 100) and keeps the enemy
// Leaf: ?IsRunnable@CAIStateGroup_VersusScorpionKing@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00963640, length 456 bytes (+ int3 padding; plain `ret`, virtual slot 11).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (PeekTC of interface 8, CTCTargetingBase, expanded), its virtual slot 29
//          GetPBestEnemyCreatureForAttack, CDefClassBase::GetSubDef<CCreatureDef> @ 0x00485815, CCharString(const char*, long)
//          @ 0x0099EBF0 / copy ctor @ 0x0099EC30 / ~CCharString @ 0x0099EAE0, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
//          CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing> @ 0x0056D050, CBaseIntelligentPointer ctor /
//          SetPItem / GetPItem / dtor @ 0x00A01B10 / 0x00A01B90 / 0x00A01B50 / 0x00A01C10 (temporary vtables 0x01238C6C
//          CIntelligentPointer<CThing>, 0x0123E7D8 CIntelligentPointer<CThingCreatureBase>), CAIStateGroupBase::GetWorld
//          @ 0x008FCFC0, CWorld::GetWorldSeed @ 0x0049D810, GFROR13 @ 0x00497890 (GFRandom expanded), the def's virtual slot 1.
// Model: shared classes only (kit C_GETSUBDEF_1); the lookup is the shared body of engine/CDefClassBase_GetSubDef.h and the search
//        that of engine/CThingSearchTools.h, both in sight of the caller as in retail's TU: with a declaration only, VC7.1 keeps
//        the out slot alive across the pointer temporaries.
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_PROTOTYPE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CBRAINOUTPUT_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING_ISRUNNABLE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CWorld.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/campfire_types.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFRandom.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_VersusScorpionKing.h"

#include "engine/CTCTargetingBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"

bool CAIStateGroup_VersusScorpionKing::IsRunnable()
{
    const CTCTargetingBase* ptc_targeting;
    GetCreature().PeekTC(&ptc_targeting);
    CThingCreatureBase* penemy = ptc_targeting->GetPBestEnemyCreatureForAttack();
    CDefPointer<const CCreatureDef> creature_def;
    if (IS_THING_ALIVE(penemy)) {
        if (penemy->PeekBaseDef().GetSubDef(&creature_def) && creature_def->CreatureGroup == 0x80000) {
            CThing* pcentre;
            if (!PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName("ARENA_CentrePoint"), &pcentre))
                pcentre = penemy;
            PArenaCentreThing = pcentre;
            GoClockwise = GFRandom(100, GetWorld().GetWorldSeed()) > 50;
            PTargetThing = penemy;
            return true;
        }
    }
    return false;
}
