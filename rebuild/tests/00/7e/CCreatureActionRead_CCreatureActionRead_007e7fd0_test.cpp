#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONSTRUCTORS
#define FABLE_RETAIL_READ_ACTION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_Read.h"
#include "engine/CSoundPair.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned constructors, copies, dtors, strings_live, random_calls;
static unsigned long creature_storage[sizeof(CThingCreatureBase)/4+1], animation_storage[64];
static const void* expected;
static void require(bool ok) { if (!ok) abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { abort(); }
CBaseIntelligentPointer::CBaseIntelligentPointer() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text,long length) : PStringData(0) { require(strcmp(text,"STANDARD_CAST")==0 && length==-1); }
CCharString::~CCharString() {}
CWideString::CWideString() : PStringData(0) { ++strings_live; }
CWideString::CWideString(const CWideString& rhs) : PStringData(rhs.PStringData) { ++strings_live; }
CWideString::~CWideString() { require(strings_live>0); --strings_live; }
CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& owner,float a,float b,const CAnimationEntry& entry,const CSoundPair& sound,long c,long d) {
    require(&owner == reinterpret_cast<CThingCreatureBase*>(creature_storage));
    require(&entry == reinterpret_cast<CAnimationEntry*>(animation_storage));
    require(a==0 && b==0 && c==0 && d==0 && sound.FirstSound==0 && sound.LastSound==0);
    ++constructors;
}
CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) { ++copies; }
CCreatureActionBase::~CCreatureActionBase() { ++dtors; }
const CAnimationEntry& __fastcall CCreatureActionBase::GetRandomAnimFromName(const CThingCreatureBase& owner,const CCharString&) {
    require(&owner == reinterpret_cast<CThingCreatureBase*>(creature_storage));
    ++random_calls;
    return *reinterpret_cast<const CAnimationEntry*>(animation_storage);
}
void CCreatureAction_Read::PerformAction() { abort(); }
void CCreatureActionBase::EditUpdate(float) { abort();  }
void CCreatureActionBase::FinishAction() { abort();  }
bool CCreatureActionBase::IsPlayingAnimation() const { abort(); return 0; }
long CCreatureActionBase::GetAnimDelayTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationIndex() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); return 0; }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); return 0; }
void CCreatureActionBase::Initialise() { abort();  }
bool CCreatureActionBase::IsStrikeEvent(long) const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventActive() const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeAction() const { abort(); return 0; }
bool CCreatureActionBase::IsPartOfComboChain() const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { abort(); return 0; }
bool CCreatureActionBase::IsVitalStrike() const { abort(); return 0; }
bool CCreatureActionBase::IsKnockdownStrike() const { abort(); return 0; }
bool CCreatureActionBase::IsBlockCounter() const { abort(); return 0; }
bool CCreatureActionBase::IsMeleeFlourish() const { abort(); return 0; }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { abort(); return 0; }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); return CCharString(); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); return 0; }
void CCreatureActionBase::OnFrameUpdate(float) { abort();  }
bool CCreatureActionBase::IsQueuable() const { abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruption() const { abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const { abort(); return 0; }
bool CCreatureActionBase::IsBlockable() const { abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHaste() const { abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); return 0; }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); return 0; }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); return 0; }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsClearingMovementVector() const { abort(); return 0; }
bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); return 0; }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); return 0; }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); return 0; }
void CCreatureActionBase::SetHitter(const CThing &) { abort();  }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort();  }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort();  }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); return 0; }
float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); return 0; }
bool CCreatureActionBase::IsToCauseRecoil() const { abort(); return 0; }
bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); return 0; }
bool CCreatureActionBase::IsPlayHitResponse() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); return 0; }
void CCreatureActionBase::OnBlowBlocked(bool) { abort();  }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort();  }
void CCreatureActionBase::UpdateActionRunningTime() { abort();  }
bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); return 0; }
bool CCreatureActionBase::PreventSneaking() const { abort(); return 0; }
void CCreatureActionBase::FrameUpdate() { abort();  }
bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); return 0; }
void CCreatureActionBase::UpdateActionMoveToPos() { abort();  }
void CCreatureActionBase::InitialiseActionMovement() { abort();  }
float CCreatureActionBase::GetFrameUpdateTime() const { abort(); return 0; }
float CCreatureActionBase::GetActionSpeedParameter() const { abort(); return 0; }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); return 0; }
bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); return 0; }
bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); return 0; }
void CCreatureActionBase::OnAnimationLoaded() { abort();  }
bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); return 0; }
static __declspec(noinline) CCreatureActionBase* clone_action(const CCreatureActionBase& action) { return action.Clone(); }
static __declspec(noinline) void release_action(CCreatureActionBase* action) { delete action; }
static void* stored_tag(const void* action) { void* p; memcpy(&p,static_cast<const char*>(action)+0xa8,sizeof(p)); return p; }
int main() {
    for(unsigned i=0;i<128;++i) {
        unsigned long token=i;
        CWideString tag;
        void* ref=i==0?0:&token; memcpy(&tag,&ref,sizeof(ref));
        CCreatureAction_Read* original = new CCreatureAction_Read(*reinterpret_cast<CThingCreatureBase*>(creature_storage), tag);
        require(stored_tag(original)==ref && strings_live==2);
        CCreatureActionBase* copy = clone_action(*original);
        require(copy!=original && stored_tag(copy)==ref && strings_live==3);
        if(i&1) { release_action(original); require(strings_live==2); release_action(copy); }
        else { release_action(copy); require(strings_live==2); release_action(original); }
        require(strings_live==1);
    }
    require(constructors==128 && copies==128 && random_calls==128 && dtors==256 && !strings_live);
    puts("007e7fd0_TEST PASS 007e82c0_TEST PASS 007e8050_TEST PASS 128 constructor/virtual-clone/virtual-delete cases"); return 0;
}