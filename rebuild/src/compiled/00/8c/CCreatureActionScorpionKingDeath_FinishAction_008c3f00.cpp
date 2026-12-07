// CCreatureAction_ScorpionKingDeath::FinishAction() -- the combat action's FinishAction, then kill the creature
// Leaf: ?FinishAction@CCreatureAction_ScorpionKingDeath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C3F00, 27 bytes: push esi ; mov esi,ecx ; call 0x00859A20 ; push 1 ; lea ecx,[esi+8] ; call 0x00A01B50 ;
//   mov ecx,eax ; call 0x004C9B80 ; pop esi ; ret.
// Identity: retail vftable 0x0126272C slot 4 (rtti-vtables.tsv, RTTI .?AVCCreatureAction_ScorpionKingDeath@@ : CCombatActionBase); Ego_r 0x008FB9E0 +
//   FableWin 0x02A261D0 ?FinishAction@CCreatureAction_ScorpionKingDeath@@UAEXXZ (public virtual); the class header's VIRTUAL_MODEL names it at slot 4.
//   Byte twin of 0x00865E20 (CCombatAction_GenericResponseToDecapitation::FinishAction).
// Callees: CCombatActionBase::FinishAction() 0x00859A20 (?FinishAction@CCombatActionBase@@MAEXXZ, protected), CBaseIntelligentPointer::GetPItem
//   0x00A01B50 (PCreature +0x08 through CIntelligentPointer::operator->), CThing::Kill(bool) 0x004C9B80 (?Kill@CThing@@QAEX_N@Z, its self).
// Port + respell (agent BEH41, uFA): the HEAD Leaf ?FinishAction@CCreatureAction_Die@@UAEXXZ named another class (CCreatureAction_Die's FinishAction
//   is Ego_r 0x00847930, a different function; NAME_FIXES) over row-local RetObj / SubObj / `Base` models emitting the made-up 0x00859A20 binder
//   ?FinishAction_00859a20@Base@@UAEXXZ (deleted). Now the PDB member on engine/CCreatureAction_ScorpionKingDeath.h VIRTUAL_MODEL and
//   the shared CCombatActionBase.h (the landed SummonerSummonInto ctor 0x008CBCF0 prelude lines). No ctor here, so no vtable is emitted.
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONKINGDEATH_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include "engine/CThing.h"
#include "engine/CCreatureAction_ScorpionKingDeath.h"

void CCreatureAction_ScorpionKingDeath::FinishAction()
{
    CCombatActionBase::FinishAction();
    PCreature->Kill(true);
}
