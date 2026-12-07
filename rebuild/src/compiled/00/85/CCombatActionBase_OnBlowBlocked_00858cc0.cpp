// CCombatActionBase::OnBlowBlocked(bool flag) -- after the creature-action handling, when both the target and the attacker are alive, the attacker's primary-slot weapon (if it carries anything) is alive, and the attacker is in state 2 or its combat type does not ignore blocks, finish this action and make the attacker recoil (CCreatureAction_GeneralInterruptedAttack "STRIKE_RECOIL")
// Retry 10b (chain-split sweep, FIXES B-16): the `GetPItem()` result is a named local `item` before it is dereferenced, which gives retail's register colouring/order (the chained call gives the parked difference).
// Port (agent BEH36 uOB, 2026-12-07): the row-local CThingCreatureBase / CCombatActionBase / CCreatureAction_GeneralInterruptedAttack /
// CTCCarrying / CCombatTypeDef / IS_THING_ALIVE models replaced by the shared headers (the 0x0087E710 Clone preamble plus ThingAlive.h,
// CTCCarrying.h, CCombatTypeDef.h). Binds the PDB spellings ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (0x006644F0;
// was the made-up ...ABVCCombatActionBase@@@Z) and ??0CCreatureAction_GeneralInterruptedAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@VCCharString@@@Z
// (0x0087CF90, ported in this run; was the stand-in PAV / PAV form). The combat type's +0x98 is the PDB RecoilStyle (RECOIL_NONE = 2).
// Leaf: ?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00858CC0, length 317 bytes (`ret 4`).
// Callees: CCreatureActionBase::OnBlowBlocked(bool) 0x006927F0, CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound const
//          0x004365B0 (interface 0x46 = CTCCarrying), CTCCarrying::GetThingInPrimarySlot 0x006A1440, CThingCreatureBase::GetCombatTypeDef
//          0x00666D10, this's slot 4 (+0x10, FinishAction), CCharString 0x0099EBF0, the CCreatureAction_GeneralInterruptedAttack ctor 0x0087CF90,
//          CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCombatActionBase 0x0062E900; literal 0x012764F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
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
#define FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_CTOR
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CCreatureAction_GeneralInterruptedAttack.h"

void CCombatActionBase::OnBlowBlocked(bool blocked)
{
    CCreatureActionBase::OnBlowBlocked(blocked);
    if (IS_THING_ALIVE(PTarget) && IS_THING_ALIVE(PCreature)) {
        bool recoil = true;
        const CTCCarrying* carrying;
        if (PCreature->PeekTC(TCI_CARRYING, &carrying)) {
            CThing* held = carrying->GetThingInPrimarySlot();
            if (!held || held->IsDead())
                recoil = false;
        }
        CThingCreatureBase* creature = PCreature.Get();
        if ((creature->GetType() == 2 || PCreature->GetCombatTypeDef().RecoilStyle != RECOIL_NONE) && recoil) {
            CThing* target = PTarget.Get();
            CThingCreatureBase* attacker = PCreature.Get();
            FinishAction();
            attacker->SetCurrentAction(CCreatureAction_GeneralInterruptedAttack(*attacker, *target, "STRIKE_RECOIL"));
        }
    }
}
