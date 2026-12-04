#define FABLE_TEST_CREATURE_ACTION_LIFETIME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_RTTI_DECLS
#include "engine/CCreatureAction_HeroLoadRangedWeapon.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static unsigned baseCopies,baseDestructs,pointerCopies,pointerDestructs;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::CBaseObject(const CBaseObject&) : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
CCreatureActionBase::CCreatureActionBase() {memset(_pad_0x08,0,sizeof _pad_0x08);}
CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase& x) : CBaseObject(x) {
 ++baseCopies;memcpy(_pad_0x08,x._pad_0x08,sizeof _pad_0x08);
}
CCreatureActionBase::~CCreatureActionBase(){++baseDestructs;}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){if(PData)abort();++pointerDestructs;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {if(PData)abort();return 0;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item){if(item || PData)abort();++pointerCopies;}
CCreatureAction_HeroLoadRangedWeapon::CCreatureAction_HeroLoadRangedWeapon() {}
void CCreatureAction_HeroLoadRangedWeapon::FinishAction() {abort();}
void CCreatureAction_HeroLoadRangedWeapon::Initialise() {abort();}
void CCreatureAction_HeroLoadRangedWeapon::PerformAction() {abort();}
bool CCreatureAction_HeroLoadRangedWeapon::IsPreventingNormalMovement() const {abort();}
bool CCreatureAction_HeroLoadRangedWeapon::IsAffectedByHaste() const {abort();}
void CCreatureActionBase::EditUpdate(float) {abort();}
void CCreatureActionBase::FinishAction() {abort();}
bool CCreatureActionBase::IsPlayingAnimation() const {abort();}
long CCreatureActionBase::GetAnimDelayTime() const {abort();}
long CCreatureActionBase::GetAnimationIndex() const {abort();}
long CCreatureActionBase::GetAnimationTransitionInTime() const {abort();}
long CCreatureActionBase::GetAnimationTransitionOutTime() const {abort();}
unsigned long CCreatureActionBase::GetAnimExtraFlags() const {abort();}
void CCreatureActionBase::Initialise() {abort();}
bool CCreatureActionBase::IsStrikeEvent(long) const {abort();}
bool CCreatureActionBase::IsStrikeEventActive() const {abort();}
bool CCreatureActionBase::IsStrikeAction() const {abort();}
bool CCreatureActionBase::IsPartOfComboChain() const {abort();}
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const {abort();}
bool CCreatureActionBase::IsVitalStrike() const {abort();}
bool CCreatureActionBase::IsKnockdownStrike() const {abort();}
bool CCreatureActionBase::IsBlockCounter() const {abort();}
bool CCreatureActionBase::IsMeleeFlourish() const {abort();}
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const {abort();}
CCharString CCreatureActionBase::GetStrikeEventHelperName() const {abort();}
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const {abort();}
void CCreatureActionBase::OnFrameUpdate(float) {abort();}
bool CCreatureActionBase::IsQueuable() const {abort();}
bool CCreatureActionBase::IsActionReadyForInterruption() const {abort();}
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const {abort();}
bool CCreatureActionBase::IsBlockable() const {abort();}
bool CCreatureActionBase::IsAffectedByHaste() const {abort();}
bool CCreatureActionBase::IsAffectedByHeroStats() const {abort();}
bool CCreatureActionBase::IsPhysicsPushableByHero() const {abort();}
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const {abort();}
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const {abort();}
bool CCreatureActionBase::IsClearingMovementVector() const {abort();}
bool CCreatureActionBase::IsToHaveEmptyHands() const {abort();}
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const {abort();}
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const {abort();}
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const {abort();}
void CCreatureActionBase::SetHitter(const CThing &) {abort();}
void CCreatureActionBase::SetHitDirection(C3DVector) {abort();}
void CCreatureActionBase::SetHitPosition(C3DVector) {abort();}
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const {abort();}
float CCreatureActionBase::GetTotalTimeSeconds() const {abort();}
bool CCreatureActionBase::IsToEvadeAllHits() const {abort();}
bool CCreatureActionBase::IsToCauseRecoil() const {abort();}
bool CCreatureActionBase::IsAbleToBeAttacked() const {abort();}
bool CCreatureActionBase::IsPlayHitResponse() const {abort();}
bool CCreatureActionBase::IsPreventingNormalMovement() const {abort();}
bool CCreatureActionBase::IsPreventingLookTurning() const {abort();}
void CCreatureActionBase::OnBlowBlocked(bool) {abort();}
void CCreatureActionBase::OnFollowUpActionFailedToAdd() {abort();}
void CCreatureActionBase::UpdateActionRunningTime() {abort();}
bool CCreatureActionBase::IsDecapitatingAttack() const {abort();}
bool CCreatureActionBase::PreventSneaking() const {abort();}
void CCreatureActionBase::FrameUpdate() {abort();}
bool CCreatureActionBase::IsUsingAnimationMovement() const {abort();}
bool CCreatureActionBase::IsUsingForcedMovement() const {abort();}
bool CCreatureActionBase::IsMovementUsingPhysics() const {abort();}
void CCreatureActionBase::UpdateActionMoveToPos() {abort();}
void CCreatureActionBase::InitialiseActionMovement() {abort();}
float CCreatureActionBase::GetFrameUpdateTime() const {abort();}
float CCreatureActionBase::GetActionSpeedParameter() const {abort();}
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const {abort();}
bool CCreatureActionBase::OverrideFaceWithDefault() const {abort();}
bool CCreatureActionBase::AllowsCombinationAnims() const {abort();}
bool CCreatureActionBase::CanAnimationTransitionOut() const {abort();}
void CCreatureActionBase::OnAnimationLoaded() {abort();}
bool CCreatureActionBase::WaitForMeshToLoad() const {abort();}

struct CreatureActionLifetimeFixture {
 static bool equal(const CCreatureAction_HeroLoadRangedWeapon& a,const CCreatureAction_HeroLoadRangedWeapon& b){
  return &a!=&b && memcmp(a._pad_0x08,b._pad_0x08,sizeof a._pad_0x08)==0 &&
     a.PRangedWeapon.GetPItem()==b.PRangedWeapon.GetPItem() &&
     a.PAmmo.GetPItem()==b.PAmmo.GetPItem();
 }
 static bool check(unsigned seed){
  unsigned c=baseCopies,b=baseDestructs,p=pointerCopies,d=pointerDestructs;
  {
   CCreatureAction_HeroLoadRangedWeapon source;
   for(unsigned i=0;i<sizeof source._pad_0x08;++i)source._pad_0x08[i]=(unsigned char)(i*13+seed);
   CCreatureAction_HeroLoadRangedWeapon copy(source);
   if(!equal(source,copy))return false;
   CCreatureActionBase* clone=source.Clone();
   if(!clone || !equal(source,*static_cast<CCreatureAction_HeroLoadRangedWeapon*>(clone)))return false;
   delete clone;
  }
  return baseCopies==c+2 && baseDestructs==b+3 && pointerCopies==p+4 && pointerDestructs==d+6;
 }
};
int main(){
 for(unsigned seed=0;seed<64;++seed)if(!CreatureActionLifetimeFixture::check(seed))return 1;
 puts(FABLE_ACTION_ROW "_TEST PASS 64");return 0;
}
