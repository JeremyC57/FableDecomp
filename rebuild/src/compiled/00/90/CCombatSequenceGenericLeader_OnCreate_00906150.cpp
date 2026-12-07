// CCombatSequence_GenericLeader::OnCreate() -- queue a new CCreatureAction_GenericLeaderCommand for the sequence's creature and target, then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906150, 130 bytes, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_GenericLeader@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_GenericLeader vftable 0x0127908C; FableWin.pdb ?OnCreate@CCombatSequence_GenericLeader@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A (0x114 bytes), ??0CCreatureAction_GenericLeaderCommand@@QAE@AAVCThingCreatureBase@@0@Z 0x008BFB80 (out of line;
//   Ego_r + FableWin; respelt from the pointer form in this run), CCountedPointer<CCombatActionBase>::Reset 0x00905FD0, PushAction 0x008B0B10,
//   CCombatSequenceBase::OnCreate 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.
// Port (agent BEH46, 2026-12-07, run uOC; landing beh45 ruling 1, the uLC2 binders): onto the shared headers (the BEH44 uBA route) --
//   engine/CCombatSequence_GenericLeader.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z), engine/CCombatAction.h and engine/CCreatureAction_GenericLeaderCommand.h (_VIRTUAL_MODEL + the new declaration-only _CTOR).
//   Was: the row-local CCountedPointer / CCombatAction_008bfb80 / CCombatSequenceBase_008b0650 models (made-up binders ?AddAction@CCombatSequenceBase_008b0650@@QAEXABUCCountedPointer@@@Z, ?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ, ??0CCombatAction_008bfb80@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z, ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z).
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
#define FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_GENERICLEADER_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_GenericLeaderCommand.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_GenericLeader.h"

void CCombatSequence_GenericLeader::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_GenericLeaderCommand(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
