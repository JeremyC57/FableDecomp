// CCombatSequenceWhisperAdvance::OnCreate() -- queue strafe-backward, strafe-forward and an interruptable mid attack, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequenceWhisperAdvance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00909BA0, 272 bytes (incl. int3 padding).
// Callees: operator new 0x00BFEA1A, CCreatureAction_StrafeBackward ctor 0x008BFD60, CCreatureAction_StrafeForward
//          ctor 0x008BFD00, CCombatActionBase ctor 0x00857F30 (inlined InterruptableMidAttack ctor, vtable
//          0x01262EDC from rtti-vtables.tsv), CCountedPointer::Reset 0x00905FD0, PushAction 0x008B0B10,
//          base OnCreate 0x008B0650, operator delete 0x00BFE9BC.
// Shape: the landed VillagerCombo OnCreate (0x00908A20) model: one counted pointer local, three
// `new action(owner +0x1c, target +0x20)` assignments through the out-of-line Reset, each handed to
// AddAction, and the local's destructor inlined at the end. The first two actions (0x114 bytes) have
// out-of-line constructors; the third is CCreatureAction_InterruptableMidAttack (0x118 bytes) whose
// inline ctor forwards to CCombatActionBase(owner, target, 150, CSoundPair()) and stores its vtable; the
// zeroed CSoundPair stores are what keep zero in ebx for the whole body. Owner/target are
// read through inline GetCreature()/GetTarget() reference getters (direct `*Creature` reads rotate eax/ecx/edx).
// HP36 (RHP34-3 unit 00905fd0): the row-local SCountBlock / CCountedPointer stand-in (callee ?Reset_00905fd0@CCountedPointer@@QAEXPAX@Z) moved
//   onto engine/CCountedPointer.h's CCountedPointer<CCombatActionBase> with the declaration-only Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL):
//   the call binds FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x00905FD0, respelled in the same unit);
//   the local is Ego_r.pdb's CCombatAction {CreatureAction} (the landed 0x009068A0 family form), handed to PushAction as itself.
//   The StrafeBackward / StrafeForward ctor declarations take the FableWin.pdb + Ego_r.pdb spelling (CThingCreatureBase&, CThingCreatureBase&)
//   (selves 0x008BFD60 / 0x008BFD00 respelled in the same unit); the target is passed as the same reference.
// Agent BEH44 (2026-12-07, the CCombatSequence OnCreate pass, landing beh42 ruling 7): port onto the shared headers (the uBA route) --
//   engine/CCombatSequenceWhisperAdvance.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and PushAction), engine/CCombatAction.h and the action headers (StrafeBackward / StrafeForward _VIRTUAL_MODEL + the new declaration-only _CTOR opt-ins: the out-of-line PDB-form ctors 0x008BFD60 / 0x008BFD00; InterruptableMidAttack the run uK2 _INLINE_CTOR).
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
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERADVANCE_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_StrafeBackward.h"
#include "engine/CCreatureAction_StrafeForward.h"
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceWhisperAdvance.h"

void CCombatSequenceWhisperAdvance::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_StrafeForward(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
