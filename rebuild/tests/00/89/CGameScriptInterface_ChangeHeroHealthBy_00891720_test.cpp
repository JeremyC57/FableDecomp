// Behaviour test for 0x00891720 CGameScriptInterface::ChangeHeroHealthBy: changes a living hero's health and, when the change is
// applied and negative (below retail's pooled 0.0f, 0x0122DEDC), reports the damage to the player gui.
// NF420 (2026-11-25): LINKED test -- it links the row object (the row function is declared here, not defined); callees are defined
// here under the row spellings (or as thiscall-compatible __fastcall fixtures), so the test observes the float literal(s) the row uses:
// a mutated literal (-> 0.5f) changes the behaviour and fails.
//
// Test taken from the Codex pass 33 unit respell/00891720: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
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
static Image<CGameScriptInterface> script;
static Image<CPlayerManager> manager;
static Image<CPlayer> player;
static Image<CThingPlayerCreature> hero;
static Image<CPlayerGui> gui;
static const CCreatureActionBase* current;
static bool expectedFlag;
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
    ++actions;
    return true;
}
CCreatureAction_Die::CCreatureAction_Die(CThingCreatureBase& owner,bool flip) : Flip(flip)
{
    assert(&owner==hero.get() && !flip && !current && expectedFlag && hits==1);
    current=this;
}
void CCreatureAction_Die::PerformAction() { abort(); }
CCreatureActionBase* CCreatureAction_Die::Clone() const { abort(); }
CCreatureActionBase::~CCreatureActionBase()
{
    assert(this==current && actions && !notifications);
    ++dtors;
    current=0;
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
int main()
{
    void* methods[60]={0};
    methods[59]=(void*)&modify;
    hero.set(0,methods);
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
}
