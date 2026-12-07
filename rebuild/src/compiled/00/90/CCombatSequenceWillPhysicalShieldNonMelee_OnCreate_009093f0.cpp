// CCombatSequence_WillPhysicalShieldNonMelee::OnCreate() -- queue the physical-shield buildup animation and the shield spell (time limit 15 s of frames), then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x009093F0, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_WillPhysicalShieldNonMelee@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_WillPhysicalShieldNonMelee vftable 0x0127A3B4; FableWin.pdb ?OnCreate@CCombatSequence_WillPhysicalShieldNonMelee@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A (0x118 / 0x124 bytes), ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0 / ??1CCharString@@QAE@XZ 0x0099EAE0 (the conditional
//   temporaries), ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z 0x008B7F80,
//   ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@JM@Z 0x008BB6F0 (both Ego_r + FableWin, bound), Reset
//   0x00905FD0, PushAction 0x008B0B10 x2, CCombatSequenceBase::OnCreate 0x008B0650. ConstantFPS 0x01375550 through the inline
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ (Ego_r + FableWin), read before the first allocation as retail does.
// Port (agent BEH46, 2026-12-07, run uOC; landing beh45 ruling 1, the uLC2 binders): onto the shared headers (the BEH44 uBA route) --
//   engine/CCombatSequence_WillPhysicalShieldNonMelee.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z), engine/CCombatAction.h and engine/CCreatureAction_PlayCombatAnimation.h (existing FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION + JACK_STAGE2_UPDATE 4-argument ctor), CCreatureAction_CastPhysicalShieldSpell.h (existing _CASTPHYSICALSHIELD + _CTOR) and engine/CMainGameComponent.h.
//   Was: the row-local action / CCountedPointer / sequence / CMainGameComponent models (made-up binders ?AddAction@CCombatSequence_WillPhysicalShieldNonMelee@@QAEXABV?$CCountedPointer@VCCreatureActionBase@@@@@Z and ?OnCreateBase@CCombatSequence_WillPhysicalShieldNonMelee@@QAEXXZ).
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
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_JACK_STAGE2_UPDATE
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELDNONMELEE_VIRTUAL_MODEL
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
#include "engine/CMainGameComponent.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CCreatureAction_CastPhysicalShieldSpell.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_WillPhysicalShieldNonMelee.h"

void CCombatSequence_WillPhysicalShieldNonMelee::OnCreate()
{
    long timeLimit = CMainGameComponent::GetConstantFPS() * 15;
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_PlayCombatAnimation(GetCreature(), GetTarget(), "ST_BUILDUP_PHYSICAL_SHIELD", true));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_CastPhysicalShieldSpell(GetCreature(), 2, true, "", timeLimit, 0.0f));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
