// CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& owner, CThing& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B9190, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x012620C4.
// Identity (proven): it stores vtable 0x012620C4 whose RTTI is .?AVCCreatureAction_ScreamerDrainOutOf@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (donor 0x029F4D50);
//   no direct callers (an out-of-line inline COMDAT).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape (family K036, representative 0x008AE160): the CSoundPair() temporary's two zero words before the pushes, the base
//   call, the vtable store -- the landed CCreatureAction_CastBattleCharge 0x008CE290 base call without derived members.
// Class: engine/CCreatureAction_ScreamerDrainOutOf.h, so the table 0x012620C4 has its 81 slots and the copy of the deleting destructor in slot 0 equals 0x006F7E40.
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
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERDRAINOUTOF_TARGET_CTOR
#include "engine/CCreatureAction_ScreamerDrainOutOf.h"
CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
}
