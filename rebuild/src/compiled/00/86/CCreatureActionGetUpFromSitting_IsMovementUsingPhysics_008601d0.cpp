//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Stand-in (owner rule 2026-11-05): CCreatureAction_GetUpFromSitting_IsMovementUsingPhysics for CCreatureAction_GetUpFromSitting::IsMovementUsingPhysics; RTTI vtable slot ?IsMovementUsingPhysics@CCreatureAction_GetUpFromSitting@@UBE_NXZ + PDB name set (fablewin).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008601d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsMovementUsingPhysics@CCreatureAction_GetUpFromSitting@@UBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#include "fable_game.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/GFROR13.h"

bool CCreatureAction_GetUpFromSitting::IsMovementUsingPhysics() const
{
    return false;
}
