// CCreatureAction_KrakenLowAttackInto::OnAnimationLoaded() -- base OnAnimationLoaded, then ActionTime = three quarters of TotalTime
// Leaf: ?OnAnimationLoaded@CCreatureAction_KrakenLowAttackInto@?A0x@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923CD0, length 32 bytes. OnAnimationLoaded is vtable slot 68 (protected `MAE`); the base is called directly here.
// Callees: CCombatActionBase::OnAnimationLoaded @ 0x00859EF0 (direct base call).
// Shape: `lea eax,[eax+eax*2]` then the signed divide-by-4 sequence (`cdq ; and edx,3 ; add ; sar 2`): a long `* 3 / 4`.
// TotalTime (+0x10) and ActionTime (+0x14) are the engine-header CCreatureActionBase names.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: this row holds every landed function of that namespace, in the order of Fable.exe; the other rows of the family include it and add no code.
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_IMMUNETOATTACK
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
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
#define FABLE_RETAIL_CTCKRAKEN_SETHEADTRACKING_INLINE
#define FABLE_RETAIL_CTCKRAKEN_PHASE_ACCESSORS_INLINE
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCBOSS_EFFECTS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_KRAKEN_ATTACK_ACTIONS
#define FABLE_RETAIL_KRAKEN_IMPLICIT_COPY
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCKraken.h"
#include "engine/CTCBoss.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CDefPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_KrakenRoar.h"
// Fidelity: scaffolding, not retail. The body of the member template, compiled for size as its home 0x005CC447 is; the functions below expand it.
#pragma optimize("s", on)
#pragma optimize("y", off)
template<> inline bool CThing::GetTC<CTCCreatureModeManager>(CTCCreatureModeManager** out)
{
    if (UsingComponents.test(TCI_ENTITY_MODE_MANAGER)) {
        ETCInterfaceType type = TCI_ENTITY_MODE_MANAGER;
        CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >* map = &Components;
        CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::iterator it = map->LowerBound(type);
        if (it == map->end() || TCI_ENTITY_MODE_MANAGER < it->first)
            it = map->end();
        *out = (CTCCreatureModeManager*)it->second;
        return true;
    }
    return false;
}
#pragma optimize("", on)
namespace {
void CCreatureAction_KrakenLowAttackInto::OnAnimationLoaded()    // 0x00923CD0
{
    CCombatActionBase::OnAnimationLoaded();
    ActionTime = TotalTime * 3 / 4;
}

void CCreatureAction_KrakenRiseUp::Initialise()    // 0x00923CF0
{
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modes;
    PCreature->GetTC(&modes);
    modes->RemoveMode(0x54);
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->StartHeadEffects();
}

void CCreatureAction_KrakenRiseUp::FinishAction()    // 0x00923DA0
{
    CTCTargeted* targeted;
    PCreature->GetTC(&targeted);
    targeted->SetTargetable(true);
    CThingAICreature* creature = static_cast<CThingAICreature*>(PCreature.Get());
    creature->SetAsImmuneToAttack(false);
    CCombatActionBase::FinishAction();
}

void CCreatureAction_KrakenReturnToWater::Initialise()    // 0x00923E10
{
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modes;
    PCreature->GetTC(&modes);
    modes->AddMode(0x54);
    CTCTargeted* targeted;
    PCreature->GetTC(&targeted);
    targeted->SetTargetable(false);
    CThingAICreature* creature = static_cast<CThingAICreature*>(PCreature.Get());
    creature->SetAsImmuneToAttack(true);
}

void CCreatureAction_KrakenReturnToWater::FinishAction()    // 0x00923EC0
{
    CCombatActionBase::FinishAction();
    CTCBoss* boss;
    PCreature->GetTC(&boss);
    boss->IncrementBossPhase();
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->SetReturnHeadToWater(false);
}

void CCreatureAction_KrakenLowAttackOutOf::Initialise()    // 0x00923F60
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->EndAttackBeam();
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenLowAttackLoop::Initialise()    // 0x00923FD0
{
    if (LoopNum == 0) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        kraken->SetHeadTracking(false);
    }
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenLowAttackLoop::FrameUpdate()    // 0x00924040
{
    if (!Interrupt) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        if (kraken->HasTargetBeenHitByKraken() && !Interrupt)
            FinishAction();
    }
    CCombatActionBase::FrameUpdate();
}

void CCreatureAction_KrakenLowAttackInto::Initialise()    // 0x009240C0
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->SetHeadTracking(false);
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenLowAttackInto::PerformAction()    // 0x00924120
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->StartLowAttackBeam();
    kraken->SetHeadTracking(true);
}

void CCreatureAction_KrakenLowChargeLoop::FrameUpdate()    // 0x00924180
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    if (PCreature->GetHealth() < StartHealth && kraken->DoesHighAttackAfterHit()) {
        kraken->SetHeadHasBeenHit(true);
        FinishAction();
    }
    CCombatActionBase::FrameUpdate();
}

void CCreatureAction_KrakenLowPoseInto::Initialise()    // 0x00924200
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->SetHeadTracking(true);
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenHighAttackLoop::Initialise()    // 0x00924260
{
    if (LoopNum == 0) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        kraken->StartHighAttackBeam();
        kraken->SetHeadTracking(true);
    }
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenHighAttackLoop::FrameUpdate()    // 0x009242D0
{
    if (!Interrupt) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        if (kraken->HasTargetBeenHitByKraken() && !Interrupt)
            FinishAction();
    }
    CCombatActionBase::FrameUpdate();
}

void CCreatureAction_KrakenHighAttackInto::Initialise()    // 0x00924350
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->SetHeadTracking(false);
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenHighAttackOutOf::Initialise()    // 0x009243B0
{
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    kraken->EndAttackBeam();
    CCombatActionBase::Initialise();
}

void CCreatureAction_KrakenLowAttackLoop::FinishAction()    // 0x00924520
{
    CCreatureActionBase::FinishAction();
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    long loops = kraken->GetKrakenDef().LowStrikeAttackLoops;
    if (IS_THING_ALIVE(PTarget) && ++LoopNum < loops) {
        if (FramesRunning < TotalTime) {
            LoopNum = loops - 2;
            Interrupt = true;
        }
        if (LoopNum == loops - 2)
            kraken->EndAttackBeam();
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackLoop(*PCreature, *PTarget, LoopNum, Interrupt));
    } else
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenLowAttackInto::FinishAction()    // 0x00924670
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget))
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackLoop(*PCreature, *PTarget, 0, false));
    else
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenLowChargeLoop::FinishAction()    // 0x00924720
{
    CCombatActionBase::FinishAction();
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    if (IS_THING_ALIVE(PTarget) && !(kraken->DoesHighAttackAfterHit() && PCreature->GetHealth() < StartHealth)) {
        ++LoopNum;
        if (LoopNum < kraken->GetKrakenDef().LowStrikeChargeLoops) {
            CThing* target = PTarget.Get();
            PCreature->SetCurrentAction(CCreatureAction_KrakenLowChargeLoop(*PCreature, *target, LoopNum));
        } else
            PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackInto(*PCreature, *PTarget));
    } else
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenLowPoseInto::FinishAction()    // 0x00924880
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget))
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowChargeLoop(*PCreature, *PTarget, 0));
    else
        PCreature->SetCurrentAction(CCreatureAction_KrakenLowAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenHighAttackLoop::FinishAction()    // 0x00924930
{
    CCreatureActionBase::FinishAction();
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    long loops = kraken->GetKrakenDef().HighStrikeAttackLoops;
    if (IS_THING_ALIVE(PTarget) && ++LoopNum < loops) {
        if (FramesRunning < TotalTime) {
            LoopNum = loops - 2;
            Interrupt = true;
        }
        if (LoopNum == loops - 2) {
            kraken->EndAttackBeam();
            kraken->SetHeadTracking(false);
        }
        CThing* target = PTarget.Get();
        PCreature->SetCurrentAction(CCreatureAction_KrakenHighAttackLoop(*PCreature, *target, LoopNum, Interrupt));
    } else
        PCreature->SetCurrentAction(CCreatureAction_KrakenHighAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenHighAttackInto::FinishAction()    // 0x00924A90
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget))
        PCreature->SetCurrentAction(CCreatureAction_KrakenHighAttackLoop(*PCreature, *PTarget, 0, false));
    else
        PCreature->SetCurrentAction(CCreatureAction_KrakenHighAttackOutOf(*PCreature));
}

void CCreatureAction_KrakenRoarInto::FinishAction()    // 0x00924B40
{
    CCreatureActionBase::FinishAction();
    PCreature->SetCurrentAction(CCreatureAction_KrakenRoarLoop(*PCreature, 0));
}

void CCreatureAction_KrakenRoarLoop::FinishAction()    // 0x00924B90
{
    CCreatureActionBase::FinishAction();
    CTCKraken* kraken;
    PCreature->GetTC(&kraken);
    if (++LoopNum < kraken->GetKrakenDef().RoarLoops)
        PCreature->SetCurrentAction(CCreatureAction_KrakenRoarLoop(*PCreature, LoopNum));
    else
        PCreature->SetCurrentAction(CCreatureAction_KrakenRoarOutOf(*PCreature));
}

CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase& creature, CThing& target)    // 0x00925330
    : CCombatActionBase(creature, target, 0, CSoundPair())
{
    {
        CCharString name("RISE_FROM_SURFACE", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenRiseUp::IsUsingAnimationMovement() const    // 0x00925390
{
    return false;
}

bool CCreatureAction_KrakenRiseUp::IsToFaceTargetAtStart() const    // 0x009253A0
{
    return true;
}

CCreatureAction_KrakenReturnToWater::CCreatureAction_KrakenReturnToWater(CThingCreatureBase& creature)    // 0x009253C0
    : CCombatActionBase(creature, 250, CSoundPair())
{
    {
        CCharString name("RETURN_UNDERWATER", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenReturnToWater::IsUsingAnimationMovement() const    // 0x00925420
{
    return false;
}

CCreatureAction_KrakenLowPoseInto::CCreatureAction_KrakenLowPoseInto(CThingCreatureBase& creature, CThing& target)    // 0x00925440
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("INTO_LOW_POSE", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenLowPoseInto::IsUsingAnimationMovement() const    // 0x009254A0
{
    return false;
}

CCreatureAction_KrakenLowChargeLoop::CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase& creature, CThing& target, long loopNum)    // 0x009254C0
    : CCombatActionBase(creature, target, 150, CSoundPair()), LoopNum(loopNum), StartHealth(creature.GetHealth())
{
    {
        CCharString name("ATTACK_LOW_CHARGE_LOOP", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenLowChargeLoop::IsUsingAnimationMovement() const    // 0x00925540
{
    return false;
}

CCreatureAction_KrakenLowAttackInto::CCreatureAction_KrakenLowAttackInto(CThingCreatureBase& creature, CThing& target)    // 0x00925560
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("INTO_ATTACK_LOW", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenLowAttackInto::IsUsingAnimationMovement() const    // 0x009255C0
{
    return false;
}

CCreatureAction_KrakenLowAttackLoop::CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase& creature, CThing& target, long loopNum, bool interrupt)    // 0x009255E0
    : CCombatActionBase(creature, target, 150, CSoundPair()), Interrupt(interrupt), LoopNum(loopNum)
{
    {
        CCharString name("ATTACK_LOW_LOOP", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenLowAttackLoop::IsUsingAnimationMovement() const    // 0x00925660
{
    return false;
}

CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase& creature)    // 0x00925680
    : CCombatActionBase(creature, 150, CSoundPair())
{
    {
        CCharString name("OUT_OF_ATTACK_LOW", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenLowAttackOutOf::IsUsingAnimationMovement() const    // 0x009256E0
{
    return false;
}

CCreatureAction_KrakenHighAttackInto::CCreatureAction_KrakenHighAttackInto(CThingCreatureBase& creature, CThing& target)    // 0x00925700
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("INTO_ATTACK_HIGH", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenHighAttackInto::IsUsingAnimationMovement() const    // 0x00925760
{
    return false;
}

CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase& creature, CThing& target, long loopNum, bool interrupt)    // 0x00925780
    : CCombatActionBase(creature, target, 150, CSoundPair()), Interrupt(interrupt), LoopNum(loopNum)
{
    {
        CCharString name("ATTACK_HIGH_LOOP", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenHighAttackLoop::IsUsingAnimationMovement() const    // 0x00925800
{
    return false;
}

CCreatureAction_KrakenHighAttackOutOf::CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase& creature)    // 0x00925820
    : CCombatActionBase(creature, 150, CSoundPair())
{
    {
        CCharString name("OUT_OF_ATTACK_HIGH", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenHighAttackOutOf::IsUsingAnimationMovement() const    // 0x00925880
{
    return false;
}

CCreatureAction_KrakenRoarInto::CCreatureAction_KrakenRoarInto(CThingCreatureBase& creature)    // 0x009258A0
    : CCombatActionBase(creature, 150, CSoundPair())
{
    {
        CCharString name("INTO_ROAR", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenRoarInto::IsUsingAnimationMovement() const    // 0x00925900
{
    return false;
}

CCreatureAction_KrakenRoarLoop::CCreatureAction_KrakenRoarLoop(CThingCreatureBase& creature, long loopNum)    // 0x00925920
    : CCombatActionBase(creature, 150, CSoundPair()), LoopNum(loopNum)
{
    {
        CCharString name("ROAR_LOOP", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenRoarLoop::IsUsingAnimationMovement() const    // 0x00925990
{
    return false;
}

CCreatureAction_KrakenRoarOutOf::CCreatureAction_KrakenRoarOutOf(CThingCreatureBase& creature)    // 0x009259B0
    : CCombatActionBase(creature, 150, CSoundPair())
{
    {
        CCharString name("OUT_OF_ROAR", -1);
        SetCombatAnimation(name);
    }
}

bool CCreatureAction_KrakenRoarOutOf::IsUsingAnimationMovement() const    // 0x00925A10
{
    return false;
}

CCreatureActionBase* CCreatureAction_KrakenRiseUp::Clone() const    // 0x00925C80
{
    return new CCreatureAction_KrakenRiseUp(*this);
}

CCreatureActionBase* CCreatureAction_KrakenReturnToWater::Clone() const    // 0x00925CB0
{
    return new CCreatureAction_KrakenReturnToWater(*this);
}

CCreatureActionBase* CCreatureAction_KrakenLowPoseInto::Clone() const    // 0x00925CE0
{
    return new CCreatureAction_KrakenLowPoseInto(*this);
}

CCreatureActionBase* CCreatureAction_KrakenLowChargeLoop::Clone() const    // 0x00925D10
{
    return new CCreatureAction_KrakenLowChargeLoop(*this);
}

CCreatureActionBase* CCreatureAction_KrakenLowAttackInto::Clone() const    // 0x00925D60
{
    return new CCreatureAction_KrakenLowAttackInto(*this);
}

CCreatureActionBase* CCreatureAction_KrakenLowAttackLoop::Clone() const    // 0x00925D90
{
    return new CCreatureAction_KrakenLowAttackLoop(*this);
}

CCreatureActionBase* CCreatureAction_KrakenLowAttackOutOf::Clone() const    // 0x00925DE0
{
    return new CCreatureAction_KrakenLowAttackOutOf(*this);
}

CCreatureActionBase* CCreatureAction_KrakenHighAttackInto::Clone() const    // 0x00925E10
{
    return new CCreatureAction_KrakenHighAttackInto(*this);
}

CCreatureActionBase* CCreatureAction_KrakenHighAttackLoop::Clone() const    // 0x00925E40
{
    return new CCreatureAction_KrakenHighAttackLoop(*this);
}

CCreatureActionBase* CCreatureAction_KrakenHighAttackOutOf::Clone() const    // 0x00925E90
{
    return new CCreatureAction_KrakenHighAttackOutOf(*this);
}

CCreatureActionBase* CCreatureAction_KrakenRoarInto::Clone() const    // 0x00925EC0
{
    return new CCreatureAction_KrakenRoarInto(*this);
}

CCreatureActionBase* CCreatureAction_KrakenRoarLoop::Clone() const    // 0x00925EF0
{
    return new CCreatureAction_KrakenRoarLoop(*this);
}

CCreatureActionBase* CCreatureAction_KrakenRoarOutOf::Clone() const    // 0x00925F30
{
    return new CCreatureAction_KrakenRoarOutOf(*this);
}
}
