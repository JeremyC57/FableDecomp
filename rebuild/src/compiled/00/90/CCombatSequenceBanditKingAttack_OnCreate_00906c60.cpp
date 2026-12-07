// CCombatSequence_BanditKingAttack::OnCreate() -- queue a CCreatureAction_BanditKingAttack on the "STRIKE_MEDIUM_FRONT" animation (face target, no forced recoil), then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_BanditKingAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906C60, 177 bytes (192 with padding), virtual (vftable slot 1).
// Callees: operator new 0x00BFEA1A (0x118 bytes), CCharString::CCharString(const char*, long = -1) 0x0099EBF0 ("STRIKE_MEDIUM_FRONT" @ 0x012778B0),
//   CCreatureAction_BanditKingAttack::CCreatureAction_BanditKingAttack(CThingCreatureBase&, CThingCreatureBase&, const CCharString&, bool, bool)
//   0x008C9410, CCountedPointer<CCombatActionBase>::Reset(CCombatActionBase*) 0x00905FD0, ~CCharString 0x0099EAE0,
//   CCombatSequenceBase::PushAction(CCombatAction&) 0x008B0B10, CCombatSequenceBase::OnCreate() 0x008B0650, the count block's deleter and
//   operator delete 0x00BFE9BC (the CCombatAction's implicit destructor).
// Agent BEH42 (2026-12-07): port onto the shared headers -- engine/CCombatSequence_BanditKingAttack.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h
//   (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget references and PushAction), the new
//   engine/CCombatAction.h (Ego_r + FableWin: one CCountedPointer<CCombatActionBase> CreatureAction, implicit special members) and
//   engine/CCreatureAction_BanditKingAttack.h (_VIRTUAL_MODEL + _CTOR: the PDB ctor ??0CCreatureAction_BanditKingAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N2@Z,
//   Ego_r 0x00900C60 + FableWin 0x02A098C0; the landed 0x008C9410 prelude). Was the row-local CCombatSequenceBase / CCountedPointer / SCountBlock /
//   CCharString / action models and the made-up ctor form ...@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@JJ@Z.
// Shape: the string temporary lives only on the allocated branch of the new-expression, so its destruction is guarded by the construction
//   flag (`test bl,1`); the K043 family form (0x009068A0): a default CCombatAction, its CreatureAction reset to the new-expression, PushAction,
//   the base OnCreate, then the implicit destructor's release.
// Pick-any: the TU emits ?ReleaseData@?$CCountedPointer@VCCombatActionBase@@@@QAEXXZ; FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes that copy symeq to
//   the owner 0x0085A640 (without it the two zero stores swap: the landed 0x009068A0 copy).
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_NATURAL_TAIL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT this TU emits then equals its owner row 0x0085A640 (Data, then Info zeroed); the leaf is unchanged
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITKINGATTACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_BanditKingAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditKingAttack.h"

void CCombatSequence_BanditKingAttack::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_BanditKingAttack(GetCreature(), GetTarget(), "STRIKE_MEDIUM_FRONT", true, false));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
