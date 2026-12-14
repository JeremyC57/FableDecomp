#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_ACTION_DIE_CLONE_PASS33
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_DIE_RTTI_DECLS
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DIE
#define FABLE_RETAIL_CPLAYERGUI
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Die.h"
#include "engine/CPlayerGui.h"

extern const float DELTA_NOTIONAL_ZERO;


const float DELTA_NOTIONAL_ZERO = 0.0001f;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(data); }
    template<class U> void set(unsigned offset,U value) {
        assert(offset+sizeof(value)<=sizeof(data));
        memcpy(data+offset,&value,sizeof(value));
    }
};
static unsigned copyCount,releases;
static const CCreatureActionBase* source;
static CCreatureActionBase* copy;
CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase& other)
{
    assert(&other==source && !copy);
    ++copyCount;
    copy=this;
}
static void exercise(const CCreatureAction_Die& original,bool expected)
{
    unsigned n=copyCount;
    source=&original;
    CCreatureActionBase* result=original.CCreatureAction_Die::Clone();
    assert(result && result==copy && result!=source && copyCount==n+1);
    assert(reinterpret_cast<const unsigned char*>(result)[0xa8]==static_cast<unsigned char>(expected));
    delete result;
    assert(!copy && releases==copyCount);
}
#ifdef FABLE_TEST_LIVE_HERO
static Image<CGameScriptInterface> script;
static Image<CPlayerManager> manager;
static Image<CPlayer> player;
static Image<CThingPlayerCreature> hero;
static Image<CPlayerGui> gui;
static const CCreatureActionBase* current;
static bool expectedFlag;
static int strings;
static unsigned hits,actions,dtors,notifications;
static float expectedAmount,after;
static CCountedPointer<CPlayerGui> view()
{
    CCountedPointer<CPlayerGui> ptr;
    ptr.Data=gui.get();
    return ptr;
}
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass=view();
CPlayer& CPlayerManager::GetMainPlayer()
{
    assert(this==manager.get());
    return *player.get();
}
#ifndef FABLE_TEST_LIVE_HERO
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return PData ? PData->object : 0;
}
#endif
static void __fastcall modify(CThingPhysical* target,void*,float amount,bool flag)
{
    assert(target==hero.get() && amount==expectedAmount && flag==expectedFlag && !hits);
    ++hits;
    hero.set(0xb4,after);
}
void CPlayerGui::AddDamageChange(float amount,bool damage)
{
    assert(this==gui.get() && amount==-expectedAmount && damage && !current && hits==1);
    ++notifications;
}
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action)
{
    assert(this==hero.get() && current==&action && hits==1 && !dtors);
    assert(!reinterpret_cast<const unsigned char*>(&action)[0xa8] && !strings);
    ++actions;
    return true;
}
static double animation;
static CAnimationEntry& entry() { return *reinterpret_cast<CAnimationEntry*>(&animation); }
static const char* text(const CCharString& name)
{
    const char* s;
    memcpy(&s,&name,sizeof(s));
    return s;
}
CCharString::CCharString(const char* s,long n)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(s)))
{
    assert(n==-1 && strings<2);
    ++strings;
}
CCharString::~CCharString() { assert(strings>0); --strings; }
static CSoundPair* __fastcall sound(const CThingCreatureBase* self, void*, CSoundPair* out,
                                  const CCharString& id)
{
    assert(self==hero.get() && strings==2 && !strcmp(text(id),"DEATH"));
    out->FirstSound=37;
    out->LastSound=83;
    return out;
}
const CAnimationEntry& __fastcall CCreatureActionBase::GetRandomAnimFromName(
        const CThingCreatureBase& owner,const CCharString& id)
{
    assert(&owner==hero.get() && strings==2 && !strcmp(text(id),"STANDARD_DIE"));
    return entry();
}
CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& owner, float speed, float blend,
    const CAnimationEntry& anim, const CSoundPair& pair, long group, long priority)
{
    assert(&owner==hero.get() && !current && strings==2);
    assert(speed==-1.0f && blend==0.0f && &anim==&entry());
    assert(pair.FirstSound==37 && pair.LastSound==83);
    assert(group==100 && priority==250);
    current=this;
}
long CCreatureAction_Die::GetAnimDelayTime() const { abort(); }
long CCreatureAction_Die::GetAnimationTransitionInTime() const { abort(); }
void CCreatureAction_Die::FinishAction() { abort(); }
void CCreatureAction_Die::Initialise() { abort(); }
void CCreatureAction_Die::OnAnimationLoaded() { abort(); }
bool CCreatureAction_Die::IsToEvadeAllHits() const { abort(); }
bool CCreatureAction_Die::IsPreventingQuickAccessItemUsage() const { abort(); }
void CCreatureAction_Die::PerformAction() { abort(); }
#else
long CCreatureAction_Die::GetAnimDelayTime() const { abort(); }
long CCreatureAction_Die::GetAnimationTransitionInTime() const { abort(); }
void CCreatureAction_Die::FinishAction() { abort(); }
void CCreatureAction_Die::Initialise() { abort(); }
void CCreatureAction_Die::OnAnimationLoaded() { abort(); }
bool CCreatureAction_Die::IsToEvadeAllHits() const { abort(); }
bool CCreatureAction_Die::IsPreventingQuickAccessItemUsage() const { abort(); }
void CCreatureAction_Die::PerformAction() { abort(); }
#endif
CCreatureActionBase::~CCreatureActionBase()
{
    if (this==copy) {
        ++releases;
        copy=0;
        return;
    }
#ifdef FABLE_TEST_LIVE_HERO
    assert(this==current && actions && !notifications);
    ++dtors;
    current=0;
#else
    abort();
#endif
}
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

#ifndef FABLE_TEST_LIVE_HERO
int main()
{
    Image<CCreatureAction_Die> model;
    for(unsigned i=0;i<4096;++i) {
        memset(model.data, i%251, sizeof(model.data));
        model.data[0xa8]=i&1;
        exercise(*model.get(),(i&1)!=0);
    }
    puts("008edbd0_TEST PASS 4096 copy and release cases");
}
#else
int main()
{
    void* methods[90]={0};
    methods[89]=(void*)&sound;
    methods[59]=(void*)&modify;
    hero.set(0,methods);
    for(int trial=0;trial!=4096;++trial) {
        actions=1;
        dtors=0;
        {
            CCreatureAction_Die die(*hero.get(),(trial&1)!=0);
            assert(current==&die && !strings);
            exercise(die,(trial&1)!=0);
            assert(reinterpret_cast<const unsigned char*>(&die)[0xa8]==(trial&1));
        }
        assert(!current && dtors==1);
    }
#ifdef FABLE_TEST_LIVE_HERO
    script.set(0x14,manager.get());
    static const float values[]={-1.0f,0.0f,0.000099f,0.0001f,0.000101f,1.0f};
    for (int i=0;i<12288;++i) {
        bool show=(i&1)!=0;
        expectedFlag=(i&2)!=0;
        int mode=(i/4)%4;
        CBaseObjectPointer node;
        node.refcount=4;
        node.object=mode==1 ? 0 : hero.get();
        player.set(0x38,mode ? &node : 0);
        hero.data[0x91]=mode==2 ? 1 : 2;
        expectedAmount=((i/16)%31-15)*0.125f;
        after=values[(i/496)%6];
        hero.set(0xb4,-after);
        hits=actions=dtors=notifications=0;
        script.get()->CGameScriptInterface::ChangeHeroHealthBy(expectedAmount,expectedFlag,show);
        bool live=mode==3;
        assert(hits==unsigned(live));
        assert(actions==unsigned(live && expectedFlag && after<0.0001f));
        assert(dtors==actions && !current);
        assert(notifications==unsigned(live && show && expectedAmount<0));
#ifdef FABLE_TEST_LIVE_HERO
        assert(node.refcount==4u-(mode==1));
#endif
    }
    puts("00891720_TEST PASS 12288 hero changes");
#endif
    puts("008edbd0_TEST PASS 4096 copy and release cases");
    puts("008ed650_TEST PASS 4096 flip and animation cases");
}
#endif
