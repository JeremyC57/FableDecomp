// CCreatureAction_BanditKingGetHit::FinishAction() -- base FinishAction; when the thing that hit is alive and a creature (type flags +0x6C bit 3),
//   answer with a CCreatureAction_BanditKingAttack: "REAR_ATTACK" (no face target, forced recoil) when hit from behind, else
//   "STRIKE_MEDIUM_FRONT" (face target, no forced recoil)
// Leaf: ?FinishAction@CCreatureAction_BanditKingGetHit@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C92C0, 235 bytes (240 with padding), virtual (Ego_r 0x00900B50 + FableWin 0x02A09630).
// Callees: CCombatAction_GenericStrikeResponseBase::FinishAction 0x008663D0, CBaseIntelligentPointer::GetPItem 0x00A01B50, the __fastcall
//   hit-from-behind test 0x008C7E50 (landed self CompareActorRotations; creature in ecx, attacker in edx), CCharString::CCharString(const char*,
//   long = -1) 0x0099EBF0 ("REAR_ATTACK" 0x01282028 / "STRIKE_MEDIUM_FRONT" 0x012778B0), the PDB ctor
//   CCreatureAction_BanditKingAttack(CThingCreatureBase&, CThingCreatureBase&, const CCharString&, bool, bool) 0x008C9410,
//   CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) 0x006644F0, ~CCombatActionBase 0x0062E900 (the temporary's implicit
//   destructor), ~CCharString 0x0099EAE0.
// Agent BEH42 (2026-12-07): port onto the shared headers -- engine/CCreatureAction_BanditKingGetHit.h (_PROTOTYPE + the new add-only
//   _FINISHACTION) over engine/CCombatAction_GenericStrikeResponseBase.h (_TYPED: PThingThatHit CIntelligentPointer<const CThing> +0x114;
//   _FINISHACTION) and engine/CCreatureAction_BanditKingAttack.h (_VIRTUAL_MODEL + _CTOR, the landed 0x008C9410 prelude), engine/ThingAlive.h
//   IS_THING_ALIVE. Was the row-local CThingCreatureBase / CCombatActionBase / BanditKingAttack / GenericStrikeResponseBase / GetHit models, the
//   stand-in member PAttacker and the made-up ctor form ...@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@JJ@Z.
// Shape (unchanged from the landed row): each branch builds a named animation string, then fetches the action's creature into a named local,
//   then the SetCurrentAction statement; the attacker and creature are named locals fetched before the hit-from-behind test.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR   // the GetHit header's inline default ctor names it (declaration only)
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGGETHIT_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGGETHIT_FINISHACTION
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
#include "engine/ThingAlive.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
#include "engine/CCreatureAction_BanditKingGetHit.h"

bool __fastcall CompareActorRotations(CThingCreatureBase* creature, CThing* attacker);   // 0x008C7E50 (landed self)

void CCreatureAction_BanditKingGetHit::FinishAction()
{
    CCombatAction_GenericStrikeResponseBase::FinishAction();
    if (IS_THING_ALIVE(PThingThatHit) && (PThingThatHit->GetTypeFlags() & 8)) {
        CThingCreatureBase* attacker = (CThingCreatureBase*)PThingThatHit.Get();
        CThingCreatureBase* creature = PCreature.Get();
        if (CompareActorRotations(creature, (CThing*)PThingThatHit.Get())) {
            CCharString animation("REAR_ATTACK");
            CThingCreatureBase* self = PCreature.Get();
            self->SetCurrentAction(CCreatureAction_BanditKingAttack(*PCreature.Get(), *attacker, animation, false, true));
        }
        else {
            CCharString animation("STRIKE_MEDIUM_FRONT");
            CThingCreatureBase* self = PCreature.Get();
            self->SetCurrentAction(CCreatureAction_BanditKingAttack(*PCreature.Get(), *attacker, animation, true, false));
        }
    }
}
