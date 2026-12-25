#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_CSUMMONERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_TYPED_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_TYPED_MEMBERS
#define FABLE_RETAIL_SUMMONERCHARGE_ACTIONS
#define FABLE_RETAIL_SUMMONERLIGHTNING_ACTIONS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_SummonerLightningAttack.h"
#include "engine/CAIStateGroup_SummonerCharge.h"
namespace {
CCreatureAction_SummonerLightningIdle::CCreatureAction_SummonerLightningIdle(CThingCreatureBase& creature)    // 0x00970240
    : CCombatActionBase(creature, 50, CSoundPair())
{
}

void CCreatureAction_SummonerLightningIdle::Initialise()    // 0x00970280
{
    {
        CCharString name("LIGHTNING_FOLLOWUP_IDLE", -1);
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
}

CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase& creature, CThing& target)    // 0x009702D0
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}

bool CCreatureAction_SummonerCharge::IsToFaceTargetAtStart() const    // 0x00970310
{
    return true;
}

void CCreatureAction_SummonerCharge::Initialise()    // 0x00970320
{
    {
        CCharString name("CHARGE", -1);
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
}

CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase& creature)    // 0x00970370
    : CCombatActionBase(creature, 150, CSoundPair())
{
}

bool CCreatureAction_SummonerChargeSuccess::IsKnockdownStrike() const    // 0x009703B0
{
    return true;
}

bool CCreatureAction_SummonerChargeSuccess::IsBlockable() const    // 0x009703C0
{
    return false;
}

void CCreatureAction_SummonerChargeSuccess::Initialise()    // 0x009703D0
{
    {
        CCharString name("CHARGE_SUCCESS", -1);
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
}

bool CCreatureAction_SummonerChargeSuccess::IsToFaceTargetAtStart() const    // 0x00970410
{
    return true;
}

CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase& creature, CThing& target)    // 0x00970420
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}

CCreatureActionBase* CCreatureAction_SummonerLightningIdle::Clone() const    // 0x009704D0
{
    return new CCreatureAction_SummonerLightningIdle(*this);
}

CCreatureActionBase* CCreatureAction_SummonerCharge::Clone() const    // 0x00970500
{
    return new CCreatureAction_SummonerCharge(*this);
}

CCreatureActionBase* CCreatureAction_SummonerChargeSuccess::Clone() const    // 0x00970530
{
    return new CCreatureAction_SummonerChargeSuccess(*this);
}
}
