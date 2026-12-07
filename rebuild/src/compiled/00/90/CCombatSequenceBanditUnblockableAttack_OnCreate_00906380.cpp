// CCombatSequence_BanditUnblockableAttack::OnCreate() -- queue an unblockable mid attack, a leap back and a combat idle for the sequence's creature and target, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_BanditUnblockableAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906380, thiscall, plain `ret`.
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_BanditUnblockableAttack vftable 0x012790DC; FableWin.pdb ?OnCreate@CCombatSequence_BanditUnblockableAttack@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A (0x114 bytes x3), ??0CCreatureAction_UnblockableMidAttack@@QAE@AAVCThingCreatureBase@@0@Z 0x008BFBE0 (out of line;
//   Ego_r + FableWin; respelt from the pointer form in this run), the inline LeapBack (vtable 0x01263024) and CombatIdle (vtable 0x012632B4) ctors
//   over CCombatActionBase::CCombatActionBase 0x00857F30, Reset 0x00905FD0, PushAction 0x008B0B10 x3, CCombatSequenceBase::OnCreate 0x008B0650.
// Port (agent BEH46, 2026-12-07, run uOC; landing beh45 ruling 1, the uLC2 binders): onto the shared headers (the BEH44 uBA route) --
//   engine/CCombatSequence_BanditUnblockableAttack.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z), engine/CCombatAction.h and engine/CCreatureAction_UnblockableMidAttack.h (_VIRTUAL_MODEL + the new declaration-only _CTOR), CCreatureAction_LeapBack.h (_VIRTUAL_MODEL + _INLINE_CTOR) and CCreatureAction_CombatIdle.h (_MAZE).
//   Was: the row-local action / CCountedPointer / CCombatSequence_BanditUnblockableAttack_NativeView models (made-up binders ?AddAction@CCombatSequence_BanditUnblockableAttack_NativeView@@QAEXABUCCountedPointer@@@Z, ?OnCreate@CCombatSequenceBase@@QAEXXZ, ??0CCreatureAction_UnblockableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z, ?Reset@CCountedPointer@@QAEXPAVCCreatureActionBase@@@Z).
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
#define FABLE_RETAIL_CCREATUREACTION_UNBLOCKABLEMIDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_UNBLOCKABLEMIDATTACK_CTOR
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_COMBATIDLE_MAZE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITUNBLOCKABLEATTACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_UnblockableMidAttack.h"
#include "engine/CCreatureAction_LeapBack.h"
#include "engine/CCreatureAction_CombatIdle.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditUnblockableAttack.h"

void CCombatSequence_BanditUnblockableAttack::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_UnblockableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_LeapBack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_CombatIdle(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
