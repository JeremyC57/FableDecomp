// CCreatureAction_NymphGetHitDie::FinishAction() -- the base strike response's FinishAction, then the nymph is killed
// Leaf: ?FinishAction@CCreatureAction_NymphGetHitDie@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9FC0, 27 bytes, virtual thiscall; slot 4 of vftable CCreatureAction_NymphGetHitDie (RTTI-port label
//   ?FinishAction@CCreatureAction_NymphGetHitDie@@UAEXXZ at this address).
// Name: Ego_r.pdb 0x00901650 + FableWin.pdb 0x02A2EFB0 ?FinishAction@CCreatureAction_NymphGetHitDie@@UAEXXZ (public virtual).
// Callees: ?FinishAction@CCombatAction_GenericStrikeResponseBase@@UAEXXZ 0x008663D0, CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +0x08),
//   ?Kill@CThing@@QAEX_N@Z 0x004C9B80.
// Port + respell (agent BEH50, 2026-12-07, run uDS; landing beh48 DERIVED_skipped_multitarget): was ?FinishAction@CCreatureAction_Die@@UAEXXZ over row-local
//   Base / CCreatureAction_Die models -- the PDB name of the other function 0x008ED830 (whose row binds it), so one name had two addresses. Now the
//   NymphGetHitDie override on the shared headers: engine/CCreatureAction_NymphGetHitDie.h (_PROTOTYPE + the new declaration-only _FINISHACTION, also
//   defined by row 0x006F5C10 so its prototype vftable binds slot 4 here) over CCombatAction_GenericStrikeResponseBase.h (_TYPED + _FINISHACTION), the
//   define block of the landed BanditKingGetHit FinishAction row 0x008C92C0 (the same base call) with the WaspQueenDie 0x008C5370 kill.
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
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR   // the prototype header's inline default ctor names it (declaration only)
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_FINISHACTION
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
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
#include "engine/CCreatureAction_NymphGetHitDie.h"

void CCreatureAction_NymphGetHitDie::FinishAction()
{
    CCombatAction_GenericStrikeResponseBase::FinishAction();
    PCreature.Get()->Kill(true);
}
