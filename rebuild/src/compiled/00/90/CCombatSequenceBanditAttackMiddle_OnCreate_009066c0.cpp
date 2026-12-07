// CCombatSequence_BanditAttackMiddle::OnCreate() -- queue two CCreatureAction_InterruptableMidAttack actions for the sequence's creature and target, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_BanditAttackMiddle@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009066c0, 237 bytes, thiscall, plain `ret`.
// Identity (proven): vtable 0x0127921C (RTTI .?AVCCombatSequence_BanditAttackMiddle@@) slot 1 (OnCreate; CCombatSequenceBase::OnCreate 0x008B0650 is the base call); Ego_r.pdb ?OnCreate@CCombatSequence_BanditAttackMiddle@@UAEXXZ; both actions store vtable 0x01262EDC (RTTI .?AVCCreatureAction_InterruptableMidAttack@@, Ego_r.pdb ??0CCreatureAction_InterruptableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z, inline here), code 150, 0x118 bytes.
// Callees: operator new 0x00BFEA1A (0x118 bytes), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long,
//   const CSoundPair&) 0x00857F30, CCountedPointer<CCombatActionBase>::Reset(CCombatActionBase*) 0x00905FD0,
//   CCombatSequenceBase::PushAction(CCombatAction&) 0x008B0B10, CCombatSequenceBase::OnCreate() 0x008B0650, operator delete 0x00BFE9BC.
// Shape (family L095): the landed CCombatSequenceWhisperBoast::OnCreate 0x0090A0B0 model with the one CCombatAction local reset and
//   pushed twice.
// Agent BEH44 (2026-12-07, the CCombatSequence OnCreate pass, landing beh42 ruling 7): port onto the shared headers (the uBA route) --
//   engine/CCombatSequence_BanditAttackMiddle.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and PushAction), engine/CCombatAction.h and engine/CCreatureAction_InterruptableMidAttack.h (_VIRTUAL_MODEL + the new _INLINE_CTOR opt-in).
//   Was the row-local CCombatAction / CCombatSequenceBase / action-class models.
// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITATTACKMIDDLE_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditAttackMiddle.h"

void CCombatSequence_BanditAttackMiddle::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
