#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_CRESOURCE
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
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define TEST_PICK
#define TEST_GROUP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEPICKUP_PASS33
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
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
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT_RTTI_DECLS
#define FABLE_RETAIL_PICKUPGAMEOBJECT_ACTIONS_PASS33
#include "engine/CCreatureAction_PickupGameObject.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCarryableDef.h"
#include "engine/CDefinitionManager.h"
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
#ifdef TEST_GROUP
static long nextID=501;
#endif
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
    owner.get()->SetCurrentAction(sample);
    sample.CCreatureAction_PickupGameObject::PerformAction();
    assert(!sample.CCreatureAction_PickupGameObject::Clone());
    assert(!sample.CCreatureAction_PickupGameObject::IsToHaveEmptyHands());
    assert(!sample.CCreatureAction_PickupGameObject::IsToReplaceItemIfRemoved());
}
#endif
static Image<CTCActionUsePickUp> component;
static Image<CThingBaseDef> baseDef;
static Image<CCarryableDef> carry;
class Manager : public CDefinitionManager {
public:
    void warm() { LoadDef(71); }
};
static Image<Manager> manager;
static CDefClassBase::CSubDefInfo info;
static unsigned calls,defs,fetches,actions,drops;
static bool found,available,accepted;
static long count() {
    long value;
    memcpy(&value,carry.bytes+4,4);
    return value;
}
static void __fastcall drop(CCarryableDef* def,void*) {
    assert(def==carry.get() && !count() && !itemPin.refcount);
    ++drops;
}
struct Row {
    long columns[3];
    CDefPointer<CDefClassBase> handle;
    Row(CDefClassBase* item):handle(item) {}
};
static Row* entries[72];
inline void CDefinitionManager::LoadDef(unsigned long index) const {
    assert(this==manager.get() && index==71);
    ++fetches;
}
static const CDefClassBase::CSubDefInfo* __fastcall lookup(
        CThingBaseDef* def,void*,const CCharString& name) {
    assert(def==baseDef.get() && calls==1 && !actions);
#ifdef TEST_GROUP
    assert(!strcmp(name.GetAsCharArray(),"CCarryableDef"));
#else
    assert(live==1);
#endif
    ++defs;
    return found?&info:0;
}
inline void CTCActionUseBase::OnActionUse(CThing& user) {
    assert(this==component.get() && &user==owner.get() && !calls && !defs);
    ++calls;
}
inline bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) {
    assert(this==owner.get() && calls==1 && defs==1 && !actions);
    assert(count()==(available?1+int(found):0));
    checkAction(action);
    ++actions;
    return accepted;
}
#ifndef TEST_GROUP
inline CCreatureAction_PickupGameObject::CCreatureAction_PickupGameObject(
        CThingCreatureBase& c,CThing& o)
    : CCreatureActionBase(c,speed,blend,animation(),CSoundPair(),actorGroup,priority),
      PObject(&o) {
    assert(&c==owner.get() && &o==item.get());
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
    Row** index=entries;
    memcpy(manager.bytes+0xa4,&index,4);
    manager.get()->warm();
    info.DefIndex=71;
    void* slots[15]={0};
    slots[14]=(void*)&lookup;
    void* release[2]={0};
    release[1]=(void*)&drop;
    void** table=slots;
    memcpy(baseDef.bytes,&table,4);
    table=release;
    memcpy(carry.bytes,&table,4);
    CDefinitionManager* mgr=manager.get();
    memcpy(baseDef.bytes+0x1c,&mgr,4);
    CThingBaseDef* def=baseDef.get();
    memcpy(item.bytes+0x70,&def,4);
    CThing* parent=item.get();
    memcpy(component.bytes+4,&parent,4);
    speed=0.05f; blend=1;
    calls=defs=0;
    component.get()->CTCActionUseBase::OnActionUse(*owner.get());
    defs=1;
    pickup();
    checkReleased();
    for(long i=0;i<8192;++i) {
        bool dead=(i&1)!=0,carrying=(i&2)!=0;
        found=(i&4)!=0; available=(i&8)!=0; accepted=(i&16)!=0;
        calls=defs=fetches=actions=drops=setCalls=lookups=0;
        owner.bytes[0x91]=dead?0xff:0xfe;
        owner.bytes[0x28]=carrying?0xff:0xbf;
#ifdef TEST_GROUP
        expected="STANDARD_CAST";
#else
        expected="CCarryableDef";
#endif
        {
            long refs=available?1:0;
            memcpy(carry.bytes+4,&refs,4);
            Row data(available?carry.get():0);
            entries[71]=&data;
            component.get()->CTCActionUsePickUp::OnActionUse(*owner.get());
            assert(!drops && count()==refs);
            entries[71]=0;
        }
        assert(calls==1 && defs==!dead && fetches==(!dead && found));
        assert(actions==(!dead && carrying) && setCalls==actions);
#ifdef TEST_GROUP
        assert(lookups==actions);
#endif
        assert(drops==unsigned(available) && !count());
        checkReleased();
    }
#ifdef TEST_GROUP
    puts("007eb110_GROUP PASS 8192");
#else
    puts("007eb110_TEST PASS 8192");
#endif
}
