// CCombatSequence_NonInterruptableBoxStrafe::OnCreate() -- queue the box strafe: strafe backward, diagonal back-right, diagonal back-left, strafe backward, then a combat idle (code 50, no sounds) through AddAction, then the base OnCreate; the counted-pointer temporary is released inline
// Leaf: ?OnCreate@CCombatSequence_NonInterruptableBoxStrafe@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009064B0, 382 bytes (384 with padding).
// Callees: operator new 0x00BFEA1A (0x114 bytes each); the out-of-line action ctors (owner, target)
//          CCreatureAction_StrafeBackward 0x008BFD60, CCreatureAction_DiagonalStrafeBR 0x008BFCA0,
//          CCreatureAction_DiagonalStrafeBL 0x008BFC40 (all three catalogued as "CCombatAction_GenericResponseToDrain";
//          the vtables they store, 0x0127FDCC / 0x0127FB3C / 0x0127F9F4, name the classes); CCombatActionBase(
//          CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30 for the inline CCreatureAction_CombatIdle
//          (vtable 0x012632B4); the counted pointer's Reset 0x00905FD0; CCombatSequenceBase::PushAction 0x008B0B10 and
//          OnCreate 0x008B0650; operator delete 0x00BFE9BC.
//
// Shape: the landed WhisperAdvance OnCreate model (0x00909BA0): one counted pointer assigned five times through
// Reset, owner/target read through inline reference getters and passed by reference (with by-pointer ctors the
// AddAction `lea` stays in eax instead of rotating eax/ecx/edx); edi is only saved for the inline CombatIdle.
// HP36 (RHP34-3 unit 00905fd0): the row-local SCountBlock / CCountedPointer stand-in (callee ?Reset_00905fd0@CCountedPointer@@QAEXPAX@Z) moved
//   onto engine/CCountedPointer.h's CCountedPointer<CCombatActionBase> with the declaration-only Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL):
//   the call binds FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x00905FD0, respelled in the same unit);
//   the local is Ego_r.pdb's CCombatAction {CreatureAction} (the landed 0x009068A0 family form), handed to PushAction as itself.
//   The StrafeBackward / DiagonalStrafeBR / DiagonalStrafeBL ctor declarations take the FableWin.pdb + Ego_r.pdb spelling (CThingCreatureBase&,
//   CThingCreatureBase&) (selves 0x008BFD60 / 0x008BFCA0 / 0x008BFC40 respelled in the same unit); the target is passed as the same reference.
// Agent BEH44 (2026-12-07, the CCombatSequence OnCreate pass, landing beh42 ruling 7): port onto the shared headers (the uBA route) --
//   engine/CCombatSequence_NonInterruptableBoxStrafe.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and PushAction), engine/CCombatAction.h and the action headers (StrafeBackward / DiagonalStrafeBR / DiagonalStrafeBL _VIRTUAL_MODEL + the new declaration-only _CTOR opt-ins: the out-of-line PDB-form ctors 0x008BFD60 / 0x008BFCA0 / 0x008BFC40; CombatIdle the existing _MAZE inline ctor).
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
#define FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBR_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBR_CTOR
#define FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBL_CTOR
#define FABLE_RETAIL_CCREATUREACTION_COMBATIDLE_MAZE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_NONINTERRUPTABLEBOXSTRAFE_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_DiagonalStrafeBR.h"
#include "engine/CCreatureAction_DiagonalStrafeBL.h"
#include "engine/CCreatureAction_CombatIdle.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_NonInterruptableBoxStrafe.h"

void CCombatSequence_NonInterruptableBoxStrafe::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_DiagonalStrafeBR(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_DiagonalStrafeBL(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_CombatIdle(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
