#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#define TEST_SHOW
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
#include "engine/CCreatureAction_ShowTrophy.h"
#define TEST_PICK
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT_RTTI_DECLS
#define FABLE_RETAIL_PICKUPGAMEOBJECT_ACTIONS_PASS33
#include "engine/CCreatureAction_PickupGameObject.h"
#define TEST_GROUP
#include "engine/CBaseObjectPointer.h"
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
static Image<CThingCreatureBase> owner;
static Image<CThing> item;
static double record[2];
static const CAnimationEntry& animation() {
    return *reinterpret_cast<const CAnimationEntry*>(record);
}
static unsigned lookups,setCalls,attached,released;
static bool warming;
static float speed,blend;
static long actorGroup,priority;
static const char* expected;
static CBaseObjectPointer ownerPin,itemPin;
class BaseProbe : public CBaseObject {};
#ifndef TEST_GROUP
static int live;
inline CCharString::CCharString(const char* name,long length)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(name))) {
    assert(length==-1 && !live && !strcmp(name,expected)); ++live;
}
inline CCharString::~CCharString() { assert(live==1); --live; }
inline const CAnimationEntry& __fastcall CCreatureActionBase::GetRandomAnimFromName(
        const CThingCreatureBase& creature,const CCharString& name) {
    assert(&creature==owner.get() && live==1);
    ++lookups;
    return animation();
}
inline CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& c,float s,float b,
        const CAnimationEntry& a,const CSoundPair& snd,long group,long p):PCreature(&c) {
    assert(&c==owner.get() && &a==&animation() && s==speed && b==blend);
    assert(group==actorGroup && p==priority && !snd.FirstSound && !snd.LastSound);
    assert(!setCalls && lookups==1);
    ++setCalls;
}
#else
long CCreatureActionBase::StaticCurrentActionID=500;
inline const CAnimationEntry* CThingCreatureBase::GetRandomLoadedAnimFromName(
        const CCharString& name,bool loaded) const {
    assert(this==owner.get() && loaded && !strcmp(name.GetAsCharArray(),expected));
    ++lookups;
    return &animation();
}
inline void CCreatureActionBase::SetAnimation(const CAnimationEntry& anim,float s,float b) {
    if(warming) return;
    assert(!setCalls && lookups==1 && PCreature.GetPItem()==owner.get() && !PItemRemoved.GetPItem());
    assert(&anim==&animation() && s==speed && b==blend);
    assert(!ActionID && TotalTime==1 && ActionTime==1 && !AnimDelayTime && !FramesRunning);
    assert(InterruptionGroupID==actorGroup && InterruptionPriority==priority);
    assert(!Sounds.FirstSound && !Sounds.LastSound && !PlayingSoundID);
    assert(ActionEvents.empty() && CutSceneEvents.begin()==CutSceneEvents.end() && DependentThings.empty());
    ++setCalls;
}
#endif
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(PData) {
        assert((PData==&ownerPin || PData==&itemPin) && PData->refcount==1);
        if(PData==&ownerPin) assert(!itemPin.refcount);
        --PData->refcount; ++released;
    }
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* value) {
    assert(!PData && (value==owner.get() || value==item.get()));
    PData=value==owner.get()?&ownerPin:&itemPin;
    assert(!PData->refcount);
    PData->object=value; PData->refcount=1; ++attached;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return PData?PData->object:0;
}
inline CCreatureActionBase::~CCreatureActionBase() {}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate() const {abort();}
inline void CCreatureActionBase::EditUpdate(float) { abort(); }
inline void CCreatureActionBase::FinishAction() { abort(); }
inline bool CCreatureActionBase::IsPlayingAnimation() const { abort(); }
inline long CCreatureActionBase::GetAnimDelayTime() const { abort(); }
inline long CCreatureActionBase::GetAnimationIndex() const { abort(); }
inline long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); }
inline long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); }
inline unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); }
inline void CCreatureActionBase::Initialise() { abort(); }
inline bool CCreatureActionBase::IsStrikeEvent(long) const { abort(); }
inline bool CCreatureActionBase::IsStrikeEventActive() const { abort(); }
inline bool CCreatureActionBase::IsStrikeAction() const { abort(); }
inline bool CCreatureActionBase::IsPartOfComboChain() const { abort(); }
inline bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
inline bool CCreatureActionBase::IsVitalStrike() const { abort(); }
inline bool CCreatureActionBase::IsKnockdownStrike() const { abort(); }
inline bool CCreatureActionBase::IsBlockCounter() const { abort(); }
inline bool CCreatureActionBase::IsMeleeFlourish() const { abort(); }
inline bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
inline CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); }
inline bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); }
inline void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
inline bool CCreatureActionBase::IsQueuable() const { abort(); }
inline bool CCreatureActionBase::IsActionReadyForInterruption() const { abort(); }
inline bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const { abort(); }
inline bool CCreatureActionBase::IsBlockable() const { abort(); }
inline bool CCreatureActionBase::IsAffectedByHaste() const { abort(); }
inline bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); }
inline bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); }
inline bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); }
inline bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); }
inline bool CCreatureActionBase::IsClearingMovementVector() const { abort(); }
inline bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); }
inline bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); }
inline bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); }
inline bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); }
inline void CCreatureActionBase::SetHitter(const CThing &) { abort(); }
inline void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
inline void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
inline CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); }
inline float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); }
inline bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); }
inline bool CCreatureActionBase::IsToCauseRecoil() const { abort(); }
inline bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); }
inline bool CCreatureActionBase::IsPlayHitResponse() const { abort(); }
inline bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); }
inline bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); }
inline void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
inline void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
inline void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
inline bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); }
inline bool CCreatureActionBase::PreventSneaking() const { abort(); }
inline void CCreatureActionBase::FrameUpdate() { abort(); }
inline bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); }
inline bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); }
inline bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); }
inline void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
inline void CCreatureActionBase::InitialiseActionMovement() { abort(); }
inline float CCreatureActionBase::GetFrameUpdateTime() const { abort(); }
inline float CCreatureActionBase::GetActionSpeedParameter() const { abort(); }
inline float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); }
inline bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); }
inline bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); }
inline bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); }
inline void CCreatureActionBase::OnAnimationLoaded() { abort(); }
inline bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); }

class TrialAction : public CCreatureActionBase {
public:
    TrialAction(const CCharString& name)
        : CCreatureActionBase(*owner.get(),speed,blend,GetRandomAnimFromName(*owner.get(),name),
                              CSoundPair(),actorGroup,priority) {}
    virtual void PerformAction() { abort(); }
    virtual CCreatureActionBase* Clone() const { abort(); }
#ifdef TEST_GROUP
    void warm() { warming=true; SetAnimation(animation(),speed,blend); warming=false; }
#endif
};
static long nextID=501;
static void checkAction(const CCreatureActionBase& action) {
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&action);
    CBaseObjectPointer* pin;
    memcpy(&pin,bytes+0xac,sizeof pin);
    assert(pin==&itemPin && pin->refcount==1 && pin->object==item.get());
    assert(ownerPin.refcount==1 && attached==released+2 && lookups==1 && setCalls==1);
#ifdef TEST_GROUP
    long id;
    memcpy(&id,bytes+0x28,sizeof id);
    assert(id==nextID++);
#endif
}
static void checkReleased() {
    assert(!ownerPin.refcount && !itemPin.refcount && attached==released);
#ifndef TEST_GROUP
    assert(!live);
#endif
}
#ifdef TEST_SHOW
inline void CCreatureAction_ShowTrophy::PerformAction() {}
inline void CCreatureAction_ShowTrophy::Initialise() {}
inline void CCreatureAction_ShowTrophy::FinishAction() {}
inline CCreatureActionBase* CCreatureAction_ShowTrophy::Clone() const { return 0; }
static void trophy(long i) {
    expected=i&1?"TROPHY":"";
    priority=2000-i; actorGroup=100; speed=-1; blend=0.95f;
    lookups=setCalls=0;
    CCharString name(expected);
    CCreatureAction_ShowTrophy sample(*owner.get(),*item.get(),name,priority);
    checkAction(sample);
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&sample);
    assert(sizeof sample==0xc0 && !memcmp(bytes+0xb0,"\0\0\0\0",5));
    CBaseObjectPointer* emitter;
    memcpy(&emitter,bytes+0xb9,sizeof emitter);
    assert(!emitter);
    sample.CCreatureAction_ShowTrophy::Initialise();
    sample.CCreatureAction_ShowTrophy::PerformAction();
    sample.CCreatureAction_ShowTrophy::FinishAction();
    assert(!sample.CCreatureAction_ShowTrophy::Clone());
}
#endif
#ifdef TEST_PICK
inline void CCreatureAction_PickupGameObject::PerformAction() {}
inline CCreatureActionBase* CCreatureAction_PickupGameObject::Clone() const { return 0; }
inline bool CCreatureAction_PickupGameObject::IsToHaveEmptyHands() const { return false; }
inline bool CCreatureAction_PickupGameObject::IsToReplaceItemIfRemoved() const { return false; }
static void pickup() {
    expected="STANDARD_CAST";
    priority=actorGroup=0; speed=0.05f; blend=1;
    lookups=setCalls=0;
    CCreatureAction_PickupGameObject sample(*owner.get(),*item.get());
    assert(sizeof sample==0xb0);
    checkAction(sample);
    sample.CCreatureAction_PickupGameObject::PerformAction();
    assert(!sample.CCreatureAction_PickupGameObject::Clone());
    assert(!sample.CCreatureAction_PickupGameObject::IsToHaveEmptyHands());
    assert(!sample.CCreatureAction_PickupGameObject::IsToReplaceItemIfRemoved());
}
#endif
int main() {
    BaseProbe probe;
    { CBaseIntelligentPointer holder; holder.SetPItem(item.get()); }
    expected="WARMUP";
    {
        CCharString name(expected);
#ifdef TEST_GROUP
        owner.get()->GetRandomLoadedAnimFromName(name,true);
        lookups=0;
#endif
        TrialAction sample(name);
#ifdef TEST_GROUP
        sample.warm();
#endif
    }
    checkReleased();
    for(long i=0;i<4096;++i) {
#ifdef TEST_SHOW
        trophy(i);
        checkReleased();
#endif
#ifdef TEST_PICK
        pickup();
        checkReleased();
#endif
    }
#ifdef TEST_GROUP
    puts("006df730_GROUP PASS 4096 pairs");
#elif defined(TEST_SHOW)
    puts("006df730_TEST PASS 4096");
#else
    puts("007eb030_TEST PASS 4096");
#endif
}
