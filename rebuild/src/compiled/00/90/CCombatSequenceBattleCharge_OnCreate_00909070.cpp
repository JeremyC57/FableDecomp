// CCombatSequence_BattleCharge::OnCreate() -- stamp the frame of last use, read the creature's CThunderBattleDef battle-charge level (0 when it has none), queue a new CCreatureAction_CastBattleCharge, then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00909070, 206 bytes, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_BattleCharge@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_BattleCharge vftable 0x0127A1BC; Ego_r.pdb + FableWin.pdb ?OnCreate@CCombatSequence_BattleCharge@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A; CCreatureAction_CastBattleCharge ctor 0x008CE290 (Ego_r + FableWin, landed in that form; new declaration-only _CTOR); CMainGameComponent::GetCurrentWorldFrame 0x004167C8 (Ego_r); CDefClassBase::GetSubDef<CThunderBattleDef> 0x008E3240 (Ego_r ??$GetSubDef@VCThunderBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCThunderBattleDef@@@@@Z, bound (witness 008dd7e0)); CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,
//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.
// Port (agent BEH47, 2026-12-07, run uON3; landing beh46 ruling 1, nf303): onto the shared headers (the BEH46 uOC route) -- engine/CCombatSequence_BattleCharge.h (_VIRTUAL_MODEL)
//   over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget references and PushAction),
//   engine/CCombatAction.h and engine/CThingBaseDef.h, engine/CThunderBattleDef.h, engine/CMainGameComponent.h, engine/CCreatureAction_CastBattleCharge.h.
//   Was: the row-local CCombatSequenceBase / CCountedPointer / action models (made-up binder ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z for PushAction,
//   and the other row-local stand-ins wsweep lists in the run README).
// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.
// Pick-any: the visible GetSubDef body (CDefClassBase_GetSubDef.h, GETSUBDEF_NOINLINE: without it the leaf DIFFERs 216v206) emits
//   ??$GetSubDef@VCThunderBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCThunderBattleDef@@@@@Z, NEQ to retail 0x008E3240 and identical (symeq) to the
//   copy the landed 0x008DD7E0 emits; HEAD's source emitted a NEQ made-up instance at the same address (T3 nf308 names this row as its binder).
#define FABLE_RETAIL_CTHUNDERBATTLEDEF_TYPENAME_INLINE   // PLAN3 S2_SILENT7: inline StatGetTypeName, so the GetSubDef<CThunderBattleDef> pick-any copy equals the home 0x008E3240 (was a call)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE   // the visible out-of-line body: VC7.1 keeps the def in edi (GOTCHA, CDefClassBase_GetSubDef.h)
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT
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
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BATTLECHARGE_VIRTUAL_MODEL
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
#include "engine/CThingBaseDef.h"
#include "engine/CThunderBattleDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CCreatureAction_CastBattleCharge.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BattleCharge.h"

void CCombatSequence_BattleCharge::OnCreate()
{
    m_frameOfLastUse = CMainGameComponent::Get()->GetCurrentWorldFrame();
    long level = 0;
    CDefPointer<const CThunderBattleDef> pthunder_battle_def;
    if (GetCreature().PeekBaseDef().GetSubDef(&pthunder_battle_def))
        level = pthunder_battle_def->BattleChargeLevel;
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_CastBattleCharge(GetCreature(), GetTarget(), false, level));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
