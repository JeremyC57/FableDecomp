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
#define TEST_TOGETHER
#define FABLE_RETAIL_CCREATUREACTION_DIE
#define FABLE_RETAIL_ACTION_DIE_CLONE_PASS33
#define FABLE_RETAIL_CCREATUREACTION_DIE_RTTI_DECLS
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
#include "engine/CCreatureAction_Die.h"
#include "engine/CBaseObjectPointer.h"
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
static Image<CThingCreatureBase> owner;
static double record[2];
static const CAnimationEntry& animation() {
    return *reinterpret_cast<const CAnimationEntry*>(record);
}
static unsigned lookups;
#ifdef TEST_LOOKUP
static int live;
inline CCharString::CCharString(const char* name,long length)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(name))) {
    assert(length==-1); ++live;
}
inline CCharString::~CCharString() { --live; }
static const CCharString* expected;
#endif
#if defined(TEST_LOOKUP) || defined(TEST_TOGETHER)
inline const CAnimationEntry* CThingCreatureBase::GetRandomLoadedAnimFromName(
        const CCharString& name,bool loaded) const {
    assert(this==owner.get() && loaded);
#ifdef TEST_TOGETHER
    assert(!strcmp(name.GetAsCharArray(),"STANDARD_DIE"));
#else
    assert(&name==expected && live==1);
#endif
    ++lookups;
    return &animation();
}
#endif
#ifdef TEST_LOOKUP
class Access : public CCreatureActionBase {
public:
    static const CAnimationEntry& choose(const CThingCreatureBase& c,const CCharString& s) {
        return GetRandomAnimFromName(c,s);
    }
};
int main() {
    for(int i=0;i<8192;++i) {
        CCharString name((i&1)?"WALK":"");
        expected=&name;
        if(!i) owner.get()->GetRandomLoadedAnimFromName(name,true);
        lookups=0;
        assert(&Access::choose(*owner.get(),name)==&animation() && lookups==1);
    }
    assert(!live);
    puts("006924b0_TEST PASS 8192");
}
#else
#ifndef TEST_TOGETHER
inline CCharString::~CCharString() { abort(); }
#endif
class BaseProbe : public CBaseObject {};
static unsigned setCalls,released,attached;
static bool warming;
static float speed,blend;
static long actorGroup,priority,first,last;
static CBaseObjectPointer pin;
long CCreatureActionBase::StaticCurrentActionID=500;
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(PData) { assert(PData==&pin && pin.refcount==1); --pin.refcount; ++released; }
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    assert(!PData && !pin.refcount && item==static_cast<CBaseObject*>(owner.get()));
    pin.object=item; pin.refcount=1; PData=&pin; ++attached;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return PData?PData->object:0;
}
inline void CCreatureActionBase::SetAnimation(const CAnimationEntry& anim,float s,float b) {
    if(warming) return;
    assert(!setCalls && PCreature.GetPItem()==owner.get() && !PItemRemoved.GetPItem());
    assert(&anim==&animation() && s==speed && b==blend);
    assert(!ActionID && TotalTime==1 && ActionTime==1 && !AnimDelayTime && !FramesRunning);
    assert(InterruptionGroupID==actorGroup && InterruptionPriority==priority);
    assert(Sounds.FirstSound==first && Sounds.LastSound==last && !PlayingSoundID);
    assert(!RunningTimeSeconds && !LastRunningTimeSeconds && !StartFrame);
    assert(PauseFrame==-1 && PauseTimer==-1 && !AddedActionAnim && !Finished && !PerformedAction);
    assert(!Initialised && !NextMovementPosWorldFrame && !PAnimEntry.Data && !PAnimEntry.Info);
    assert(!PPreceedingPAnimEntry.Data && !PPreceedingPAnimEntry.Info);
    assert(ActionEvents.empty() && CutSceneEvents.begin()==CutSceneEvents.end() && DependentThings.empty());
    ++setCalls;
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
    TrialAction(const CSoundPair& pair)
        : CCreatureActionBase(*owner.get(),speed,blend,animation(),pair,actorGroup,priority) {}
    virtual void PerformAction() { abort(); }
    virtual CCreatureActionBase* Clone() const { abort(); }
    void warm() { warming=true; SetAnimation(animation(),speed,blend); warming=false; }
    long id() const { return ActionID; }
};
#ifdef TEST_TOGETHER
void CCreatureAction_Die::FinishAction() { abort(); }
void CCreatureAction_Die::Initialise() { abort(); }
void CCreatureAction_Die::OnAnimationLoaded() { abort(); }
long CCreatureAction_Die::GetAnimDelayTime() const { abort(); }
long CCreatureAction_Die::GetAnimationTransitionInTime() const { abort(); }
bool CCreatureAction_Die::IsToEvadeAllHits() const { abort(); }
bool CCreatureAction_Die::IsPreventingQuickAccessItemUsage() const { abort(); }
void CCreatureAction_Die::PerformAction() { abort(); }
CCreatureActionBase* CCreatureAction_Die::Clone() const { abort(); }
static CSoundPair* __fastcall sound(const CThingCreatureBase* self,void*,CSoundPair* result,const CCharString& name) {
    assert(self==owner.get() && !strcmp(name.GetAsCharArray(),"DEATH"));
    result->FirstSound=first; result->LastSound=last; return result;
}
#endif
int main() {
    assert(sizeof(CCreatureActionBase)==0xa8);
    BaseProbe probe;
    { CBaseIntelligentPointer holder; holder.SetPItem(owner.get()); }
    attached=released=0;
    long next=500;
#ifdef TEST_TOGETHER
    void* virtuals[90]={0};
    virtuals[89]=(void*)&sound;
    void** table=virtuals;
    memcpy(owner.bytes,&table,sizeof table);
    owner.get()->GetRandomLoadedAnimFromName(CCharString("STANDARD_DIE"),true);
#endif
    for(long i=0;i<4096;++i) {
        first=i-1; last=2*i; actorGroup=i%7; priority=5-i;
        speed=i%2?-1.0f:float(i)/8; blend=float(i%9)/4;
        CSoundPair pair; pair.FirstSound=first; pair.LastSound=last;
        setCalls=0;
        {
            TrialAction sample(pair);
            sample.warm();
            assert(setCalls==1 && sample.id()==next++ && pin.refcount==1);
        }
        assert(!pin.refcount && attached==released);
#ifdef TEST_TOGETHER
        setCalls=lookups=0; actorGroup=100; priority=250;
        speed=-1; blend=0;
        {
            CCreatureAction_Die die(*owner.get(),(i&1)!=0);
            long id;
            memcpy(&id,reinterpret_cast<const unsigned char*>(&die)+0x28,sizeof id);
            assert(id==next++ && setCalls==1 && lookups==1 && pin.refcount==1);
            assert(reinterpret_cast<const unsigned char*>(&die)[0xa8]==(i&1));
        }
        assert(!pin.refcount && attached==released);
#endif
    }
#ifdef TEST_TOGETHER
    puts("00693b30_GROUP PASS 4096 base and derived pairs");
#else
    puts("00693b30_TEST PASS 4096");
#endif
}
#endif
