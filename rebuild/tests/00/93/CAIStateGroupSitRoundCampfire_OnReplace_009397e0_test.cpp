#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#include "fable_game.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/GFROR13.h"
template<class T> union Image {
    double alignment;
    unsigned char data[sizeof(T)];
    T* clear(){memset(data,0,sizeof(data));return reinterpret_cast<T*>(data);}
    template<class U> U& field(unsigned offset){return *reinterpret_cast<U*>(data+offset);}
};
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static void bind(unsigned char* data,Component* entries,int count) {
    Component** span=reinterpret_cast<Component**>(data+0x44);
    span[0]=entries;span[1]=span[2]=entries+count;
    for(int i=0;i<count;++i) {
        unsigned k=entries[i].first;
        data[0x20+k/8]|=1<<(k%8);
    }
}
typedef CAIStateGroup_SitRoundCampfire Campfire;
static Image<Campfire> state;
static Image<CThingObject> fire;
static Image<CAIBrain> brain;
static Image<CThingAICreature> resident;
static Image<CTCCreatureModeManager> modes;
static Image<CTCCreatureModeManager::CModeBase> mode;
static Image<CTCIdleScheduler> scheduler;
static Image<CTCSingleUserActionPoints> seats;
static Image<CWorld> world;
static CThingAICreature* guest;
static unsigned long seed;
static long frame, seat;
static bool canStand,onFloor;
static int trial,falls,queries,removals,outputs,requests,released,animations;
#define CHECK(c) do { if(!(c)){printf("case %d at %d\n",trial,__LINE__);exit(2);} }while(0)
long CMainGameComponent::ConstantFPS=30;
inline CCharString::CCharString():PStringData(0){}
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {return reinterpret_cast<CBaseObject*>(PData);}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){PData=reinterpret_cast<CBaseObjectPointer*>(p);}
inline CCharString::CCharString(const char* text,long):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))){}
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){}
inline CCharString::~CCharString(){}
inline long __fastcall CWorld::GetFrame(){return frame;}
inline unsigned long* CAIStateGroupBase::GetPWorldSeed() const {return &seed;}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate()const {abort();}
inline CNavigationInput::CNavigationInput(){}
inline CBrainOutput::CBrainOutput():Types(0){}
inline CCreatureActionBase::~CCreatureActionBase(){}
inline CCombatActionBase::~CCombatActionBase(){}
inline bool CThingCreatureBase::IsFreeToPerformAction(const CCreatureActionBase&) const {CHECK(this==guest);return canStand;}
// Unexpected action callbacks are fatal in this fixture.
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
inline void CCombatActionBase::PerformAction() { abort(); }
inline CCreatureActionBase* CCombatActionBase::Clone() const { abort(); }
inline void CCreatureAction_GetUpFromSitting::PerformAction() { abort(); }
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline void CCreatureAction_GetUpFromSitting::Initialise(){abort();}
#ifndef FABLE_TEST_SITTING_ACTION
inline bool CCreatureAction_GetUpFromSitting::IsPreventingNormalMovement()const{abort();}
inline bool CCreatureAction_GetUpFromSitting::IsPreventingLookTurning()const{abort();}
inline bool CCreatureAction_GetUpFromSitting::IsMovementUsingPhysics()const{abort();}
#endif
inline void CCreatureAction_GetUpFromSitting::OnAnimationLoaded(){abort();}
inline C3DVector CCombatActionBase::GetNextPos() const { abort(); }
inline bool CCombatActionBase::IsToUseRotationInAnimation() const { abort(); }
inline bool CCombatActionBase::IsToAlignWithGroundNormal() const { abort(); }
inline bool CCombatActionBase::IsToFaceTarget() const { abort(); }
inline bool CCombatActionBase::IsToFaceTargetAtStart() const { abort(); }
inline C3DVector CCombatActionBase::GetActionMovementVector() const { abort(); }
inline bool CCombatActionBase::IsToPerformActionOnStrike() const { abort(); }
inline bool CCombatActionBase::IsToHitProneThings() const { abort(); }
inline float CCombatActionBase::GetIsToFaceTargetCone() const { abort(); }
inline float CCombatActionBase::GetIsToFaceTargetMinDist() const { abort(); }
inline float CCombatActionBase::GetDamageMultiplier() const { abort(); }
inline void CCombatActionBase::FrameUpdate() { abort(); }
inline void CCombatActionBase::OnAnimationLoaded() { abort(); }
inline void CCombatActionBase::FinishAction() { abort(); }
inline long CCombatActionBase::GetAnimDelayTime() const { abort(); }
inline long CCombatActionBase::GetAnimationIndex() const { abort(); }
inline long CCombatActionBase::GetAnimationTransitionInTime() const { abort(); }
inline unsigned long CCombatActionBase::GetAnimExtraFlags() const { abort(); }
inline bool CCombatActionBase::IsStrikeEvent(long) const { abort(); }
inline bool CCombatActionBase::IsStrikeEventActive() const { abort(); }
inline bool CCombatActionBase::IsStrikeAction() const { abort(); }
inline bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
inline CCharString CCombatActionBase::GetStrikeEventHelperName() const { abort(); }
inline bool CCombatActionBase::IsActionReadyForInterruption() const { abort(); }
inline bool CCombatActionBase::IsActionReadyForInterruptionByMovement(const C3DVector&) const { abort(); }
inline float CCombatActionBase::GetTotalTimeSeconds() const { abort(); }
inline void CCombatActionBase::OnBlowBlocked(bool) { abort(); }
inline void CCombatActionBase::UpdateActionRunningTime() { abort(); }
inline float CCombatActionBase::GetFrameUpdateTime() const { abort(); }
inline bool CCombatActionBase::AllowsCombinationAnims() const { abort(); }
inline bool CCombatActionBase::IsVitalStrike() const { abort(); }
inline bool CCombatActionBase::IsKnockdownStrike() const { abort(); }
inline bool CCombatActionBase::IsBlockCounter() const { abort(); }
inline bool CCombatActionBase::IsMeleeFlourish() const { abort(); }
inline bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
inline bool CCombatActionBase::IsBlockable() const { abort(); }
inline CTCWeaponTrail* CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long&) const { abort(); }
inline bool CCombatActionBase::IsDecapitatingAttack() const { abort(); }
inline bool CCombatActionBase::IsUsingAnimationMovement() const { abort(); }
inline bool CCombatActionBase::IsMovementUsingPhysics() const { abort(); }
inline void CCombatActionBase::UpdateActionMoveToPos() { abort(); }
inline void CCombatActionBase::InitialiseActionMovement() { abort(); }
inline void CCombatActionBase::Initialise(){abort();}
inline CCombatActionBase::CCombatActionBase(CThingCreatureBase& c,long priority,const CSoundPair& sound) {
    CHECK(&c==guest && priority==50);
    const long* pair=reinterpret_cast<const long*>(&sound);CHECK(pair[0]==0&&pair[1]==0);
}
inline void CCombatActionBase::SetCombatAnimation(const CCharString& animation){
    CHECK(!strcmp(*reinterpret_cast<const char* const*>(&animation),"ST_STAND_UP_FROM_FLOOR"));++animations;
}
#ifdef FABLE_TEST_SITTING_ACTION
inline CCombatActionBase::CCombatActionBase(const CCombatActionBase&) {
    ++requests;
    CHECK(canStand);
}
#else
inline CCreatureActionBase* CCreatureAction_GetUpFromSitting::Clone()const{
    ++requests;CHECK(canStand&&SittingMode==0&&!RemoveOnPerformAction);
    return new CCreatureAction_GetUpFromSitting(*guest,CCharString("ST_STAND_UP_FROM_FLOOR"),0,false);
}
#endif
inline void CAIBrain::SetOutput(const CBrainOutput& out){
    CHECK(requests==1 && (*reinterpret_cast<const unsigned long*>(&out)&8));++outputs;
}
inline const CWorld& CAIStateGroupBase::PeekWorld()const{return *reinterpret_cast<const CWorld*>(world.data);}
inline void CTCUserActionPointBase::SetActionPointAsFree(long k){CHECK(k==seat);++released;}
inline void CTCIdleScheduler::ChooseNewIdle(){++falls;}
inline void CTCCreatureModeManager::RemoveMode(unsigned long m){CHECK(m==NCreatureMode::MODE_SIT_FLOOR);++removals;}
static NCreatureMode::EMode FABLE_FASTCALL modeType(void*,void*) {
    return static_cast<NCreatureMode::EMode>(onFloor?NCreatureMode::MODE_SIT_FLOOR:0);
}
inline CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode()const{
    static void* slots[2]={0,reinterpret_cast<void*>(&modeType)};
    ++queries;mode.field<void**>(0)=slots;return *reinterpret_cast<CModeBase*>(mode.data);
}
template<class F> static void requireBoundary(F f) { CHECK(f != 0); }
struct CampfireFixture : Campfire {
    static void checkBindings() {
        requireBoundary(&CampfireFixture::PeekWorld);
        requireBoundary(&CampfireFixture::GetPWorldSeed);
        requireBoundary(&CTCUserActionPointBase::SetActionPointAsFree);
        requireBoundary(&CTCIdleScheduler::ChooseNewIdle);
        requireBoundary(&CTCCreatureModeManager::GetCurrentMode);
        requireBoundary(&CTCCreatureModeManager::RemoveMode);
        requireBoundary(&CAIBrain::SetOutput);
        requireBoundary(&CThingCreatureBase::IsFreeToPerformAction);
        requireBoundary(&CWorld::GetFrame);
        requireBoundary(&CBaseIntelligentPointer::GetPItem);
        guest=resident.clear();
        CBrainOutput output;
        CCreatureAction_GetUpFromSitting action(*guest,CCharString("ST_STAND_UP_FROM_FLOOR"),0,false);
        CHECK(animations==1);
#ifdef FABLE_TEST_SITTING_ACTION
        canStand=true;
        CCreatureAction_GetUpFromSitting copy(action);
        CHECK(copy.IsPreventingNormalMovement());
        CHECK(copy.IsPreventingLookTurning());
        CHECK(!copy.IsMovementUsingPhysics());
        CHECK(requests==1);
#endif
    }
};
int main(){
    CampfireFixture::checkBindings();
    for(int i=0;i<16384;++i) {
        ++trial;falls=queries=removals=outputs=requests=released=animations=0;
        Campfire* c=state.clear();state.field<CAIBrain*>(4)=brain.clear();
        guest=resident.clear();brain.field<CThingAICreature*>(0x18)=guest;
        Component parts[2];parts[0]=Component(TCI_ENTITY_MODE_MANAGER,modes.clear());parts[1]=Component(TCI_IDLE_SCHEDULER,scheduler.clear());
        bind(resident.data,parts,1+((i>>6)&1));
        CThingObject* camp=fire.clear();Component point(TCI_SINGLE_USER_ACTION_POINTS,seats.clear());
        bind(fire.data,&point,1);
        state.field<CThingObject*>(0x18)=(i&1)?camp:0;
        seat=(i>>5)-7;state.field<long>(0x1c)=seat;
        state.data[0x20]=(i&2)!=0;fire.data[0x91]=(i&4)!=0;
        state.data[0x21]=(i&8)!=0;onFloor=(i&16)!=0;canStand=(i&32)!=0;
        state.field<unsigned long>(0x24)=111;
        seed=17UL*i+37;frame=i*12347-8;
        unsigned long next=seed*9377+9439;next=next/8192UL+next*524288UL;
        bool stand=(i&8)||onFloor;
        c->Campfire::OnReplace();
        CHECK(released==((i&7)==3));CHECK(queries==int(!(i&8)));CHECK(removals==int(stand));
        CHECK(!state.data[0x21]);CHECK(outputs==(stand&&canStand));
#ifdef FABLE_TEST_SITTING_ACTION
        CHECK(animations==int(stand)&&requests==outputs);
#else
        CHECK(animations==int(stand)+outputs&&requests==outputs);
#endif
        CHECK(falls==((i>>6)&1));CHECK(seed==(stand?next:17UL*i+37));
        CHECK(state.field<unsigned long>(0x24)==(stand?frame+300+next%1500:111));
    }
    printf("%d transitions\n009397e0_TEST PASS\n",trial);return 0;
}
