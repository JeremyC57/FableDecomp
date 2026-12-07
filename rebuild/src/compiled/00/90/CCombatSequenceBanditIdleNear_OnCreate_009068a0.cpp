// CCombatSequence_BanditIdleNear::OnCreate() -- queue a new CCreatureAction_LeapBack for the sequence's creature and target, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_BanditIdleNear@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009068A0, 150 bytes, thiscall, plain `ret`.
// Identity (proven): CCombatSequence_BanditIdleNear vtable 0x0127930C slot 1 (OnCreate); the manifest label is the FableWin.pdb name; the inline action
//   constructor stores vtable 0x01263024 (RTTI .?AVCCreatureAction_LeapBack@@; FableWin.pdb ??0CCreatureAction_LeapBack@@QAE@AAVCThingCreatureBase@@0@Z).
// Callees: operator new 0x00BFEA1A (0x114 bytes), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long,
//   const CSoundPair&) 0x00857F30, CCountedPointer<CCombatActionBase>::Reset(CCombatActionBase*) 0x00905FD0,
//   CCombatSequenceBase::PushAction(CCombatAction&) 0x008B0B10, CCombatSequenceBase::OnCreate() 0x008B0650, the count block's
//   deleter and operator delete 0x00BFE9BC (the CCombatAction's implicit destructor).
// Shape (family K043, representative 0x009068A0): a default CCombatAction (two zero words), its CreatureAction reset to the
//   null-tested new-expression (the action's inline constructor: base call with priority 50 and a zero CSoundPair, vtable), the
//   protected PushAction, the base OnCreate, then the counted pointer's release (re-reading the block after the decrement).
// Agent BEH44 (2026-12-07, the CCombatSequence OnCreate pass, landing beh42 ruling 7): port onto the shared headers (the uBA route) --
//   engine/CCombatSequence_BanditIdleNear.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS),
//   engine/CCombatAction.h, and engine/CCreatureAction_LeapBack.h (_VIRTUAL_MODEL + the new _INLINE_CTOR opt-in). Was the row-local
//   CThingCreatureBase / CSoundPair / CCombatActionBase / CCreatureAction_LeapBack / CCombatAction / CCombatSequenceBase models.
// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ?ReleaseData@?$CCountedPointer@VCCombatActionBase@@@@QAEXXZ copy symeq to its
//   owner 0x0085A640 (Data, then Info zeroed; landing beh42 ruling 3: the HEAD row emitted the swapped copy).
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
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITIDLENEAR_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_LeapBack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditIdleNear.h"

void CCombatSequence_BanditIdleNear::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_LeapBack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
