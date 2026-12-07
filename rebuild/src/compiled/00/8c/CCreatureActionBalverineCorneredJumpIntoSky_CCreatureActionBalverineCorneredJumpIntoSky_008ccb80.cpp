// CCreatureAction_BalverineCorneredJumpIntoSky::CCreatureAction_BalverineCorneredJumpIntoSky(CThingCreatureBase&, CThingCreatureBase&, const C3DVector&)
//   -- CCombatActionBase(creature, target, 150, a zero CSoundPair), EndPos = the end position's address, then the class vtable
// Leaf: ??0CCreatureAction_BalverineCorneredJumpIntoSky@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CCB80, `ret 0Ch`. PDB spelling Ego_r 0x00904100 + FableWin 0x029F6370. Vtable 0x012837C4,
//   ??_7CCreatureAction_BalverineCorneredJumpIntoSky@@6B@ (the header's VIRTUAL_MODEL overrides).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape: the EndPos store (+0x114) sits before the vtable store (an init-list member's plain store sinks the vtable store below it). EndPos is
//   `C3DVector*` in Ego_r while the argument is `const C3DVector&`: the address is stored through a cast.
// Port + respell (agent BEH43, run uBV): was the row-local CSoundPair / CCombatActionBase / one-slot class models and the pointer-form self
//   ??0CCreatureAction_BalverineCorneredJumpIntoSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@PAVC3DVector@@@Z; now
//   engine/CCreatureAction_BalverineCorneredJumpIntoSky.h (_VIRTUAL_MODEL + the new add-only _CTOR) on the landed LungeAttack ctor 0x008CCC70 prelude.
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
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_CTOR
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
#include "engine/CCreatureAction_BalverineCorneredJumpIntoSky.h"

CCreatureAction_BalverineCorneredJumpIntoSky::CCreatureAction_BalverineCorneredJumpIntoSky(CThingCreatureBase& creature, CThingCreatureBase& target,
    const C3DVector& end_pos)
    : CCombatActionBase(creature, target, 150, CSoundPair())
    , EndPos((C3DVector*)&end_pos)
{
}
