// CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase&)
// Leaf: ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B9150. FableWin.pdb has the name (one PDB) and takes the function from combat_action_screamer.obj, right behind
//   its first user CCreatureAction_ScreamerDrainAttack::FinishAction: an inline constructor of the class header. The unnamed-namespace helper creates an
//   object, so the compiler writes the constructor (the helper is internal, no address).

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERDRAINOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERDRAINOUTOF_INLINE_CTORS
#include "engine/CCreatureAction_ScreamerDrainOutOf.h"

namespace {
CCreatureActionBase* CreateScreamerDrainOutOf(CThingCreatureBase& creature)
{
    return new CCreatureAction_ScreamerDrainOutOf(creature);
}
}
