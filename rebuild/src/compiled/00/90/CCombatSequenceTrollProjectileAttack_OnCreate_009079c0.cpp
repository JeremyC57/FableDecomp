// CCombatSequence_TrollProjectileAttack::OnCreate() -- queue two CCreatureAction_TrollProjectileAttack actions ("PROJECTILE_ATTACK_FIRST", then
//   "PROJECTILE_ATTACK_SECOND"), then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_TrollProjectileAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009079C0, thiscall, plain `ret`. Identity: slot 1 of the CCombatSequence_TrollProjectileAttack vftable 0x0127980C;
//   Ego_r.pdb + FableWin.pdb ?OnCreate@CCombatSequence_TrollProjectileAttack@@UAEXXZ (self unchanged).
// Callees: operator new 0x00BFEA1A, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 (the by-value-converted name temporaries, destroyed under the flag bits
//   ebx & 1 / & 2 because `new` may return null), the action ctor in its FableWin reference form ??0CCreatureAction_TrollProjectileAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z
//   0x009080B0 (ported in this run), CCountedPointer<CCreatureActionBase>::Reset 0x00905FD0, ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10,
//   ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650.
// Port (agent BEH49, 2026-12-07, run uTP): onto the shared headers, the BEH48 uAC3 form (0x00907D00): was a row-local CCountedPointer / SCountBlock model,
//   a cast of it to CCombatAction, and the pointer-form ctor binder ??0CCreatureAction_TrollProjectileAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z
//   (in no PDB set; TABLE_CHANGES replace). Now engine/CCombatSequence_TrollProjectileAttack.h (_VIRTUAL_MODEL) with CCombatAction (engine/CCombatAction.h).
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_ANIMNAME
#define FABLE_RETAIL_CCOMBATSEQUENCE_TROLLPROJECTILEATTACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_TrollProjectileAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_TrollProjectileAttack.h"

void CCombatSequence_TrollProjectileAttack::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_TrollProjectileAttack(GetCreature(), GetTarget(), "PROJECTILE_ATTACK_FIRST"));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_TrollProjectileAttack(GetCreature(), GetTarget(), "PROJECTILE_ATTACK_SECOND"));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
