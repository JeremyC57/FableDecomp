#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTCHITLOCATIONS_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CTCHITLOCATIONS_TRIANGLE
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE

#define FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE
#include "engine/CHitParameters.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHitLocations.h"
#include "engine/CCombatActionBase.h"

#include "engine/CBaseObjectPointer.h"
#include "engine/NHitLocations_CHitLocation.h"
#include "engine/CAnimationEntry.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef std::pair<C3DVector,C3DVector> Segment;
static unsigned calls,damage,actions,checks,normalised;
static unsigned contact,mode;
static bool omit_existing, allow_action;
static CThingGameObject* expected_target;
static CThingCreatureBase* instigator;
static NHitLocations::CHitLocation hit;
namespace NGlobalConsole { long GCombatActionHitThingsPauseFrames =7; }
bool g_ProcessFramesRunningForOnHit=false;
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
static CCombatActionBase::CStrikeEvent* event;
static void require(bool ok){ if(!ok){fprintf(stderr,"fixture failed at mode %u call %u damage %u\n",mode,calls,damage);abort();} }
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){delete PData;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return PData ? PData->object : 0;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* obj){
 if(!PData && obj)PData=new CBaseObjectPointer;
 if(PData)PData->object=obj;
}
CCharString::CCharString():PStringData(0){}
CCharString::~CCharString(){}
CTCBase::CTCBase(CThing& thing):ParentThing(&thing){}
CTCHitLocations::CTCHitLocations(CThing& thing):CTCBase(thing){}
class Locations : public CTCHitLocations {
public: Locations(CThing& thing):CTCHitLocations(thing){}
 ETCInterfaceType GetInterfaceType()const{return TCI_HIT_LOCATIONS;}
 CCharString GetClassTypeName()const{return CCharString();}
};
class Target : public CThingGameObject {
public:
 void install(CTCBase* comp){Components.clear();UsingComponents[TCI_HIT_LOCATIONS]=comp!=0;if(comp)Components.push_back(std::pair<ETCInterfaceType,CTCBase*>(TCI_HIT_LOCATIONS,comp));Dead=false;}
 void OnHit(CHitParameters&){++damage;}
};
CCombatActionBase::CCombatActionBase(long){}
class Action : public CCombatActionBase {
public:
 Action() : CCombatActionBase(0L){}
 void prepare(CThingGameObject* target){
   PCreature.SetPItem(instigator);PTarget.SetPItem(target);HitThing=false;HitCreature=false;PerformedAction=false;RunningTimeSeconds=3.0f;LastRunningTimeSeconds=1.0f;FrameUpdatePauseFrames=0;
 }
 void PerformAction(){++actions;}
 bool IsToPerformActionOnStrike()const{return allow_action;}
 void run(unsigned m,const Segment& a,const Segment& b,CThingGameObject& thing){
   if(m==0)ProcessPossibleCreatureStrikeEvent(0.25f,a,b,thing);
   if(m==1)ProcessPossibleProneThingsStrikeEvent(0.25f,a,b,thing);
   if(m==2)ProcessPossibleShotStrikeEvent(0.25f,a,b,thing);
   if(m==3)ProcessPossibleObjectStrikeEvent(0.25f,a,b,thing);
 }
 void check(bool touch,bool active,bool time_enabled){
   require(HitThing==touch && HitCreature==(touch&&mode==0));require(FrameUpdatePauseFrames==(touch?7:0));
   require(PerformedAction==(touch && active && mode<2));require(RunningTimeSeconds==(touch&&time_enabled?2.0f:3.0f));
 }
};
bool CCombatActionBase::IsThingInStruckThingList(const CThingGameObject& t)const{require(&t==expected_target);return omit_existing;}
CCombatActionBase::CStrikeEvent* CCombatActionBase::GetPActiveStrikeEvent(){return event;}
bool CCreatureActionBase::HasPerformedAction()const{return PerformedAction;}
CThing* CCombatActionBase::GetWeaponUsedInStrikeAction()const{return 0;}
static NHitLocations::CHitLocation* collision(C3DVector& pos,C3DVector& normal,float tol){
 require(tol==0.25f);++calls;if(calls!=contact)return 0;
 pos=C3DVector(1,2,0);normal=C3DVector(0,0,1);return &hit;
}
NHitLocations::CHitLocation* CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithTriangle(const std::vector<C3DVector>& triangle,C3DVector& pos,C3DVector& normal,float tol){
 require(mode<3 && triangle.size()==3);return collision(pos,normal,tol);
}
NHitLocations::CHitLocation* CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine(const C3DVector&,const C3DVector&,C3DVector& pos,C3DVector& normal,float tol){
 require(mode==3);return collision(pos,normal,tol);
}
CHitParameters::CHitParameters(){}
CHitParameters::~CHitParameters(){}
C3DVector& C3DVector::AccurateNormalise(){++normalised;float z=sqrt(X*X+Y*Y+Z*Z);X/=z;Y/=z;Z/=z;return *this;}
void CThingGameObject::GetMeleeHitParameters(NHitLocations::CHitLocation* location,CThing& hitter,CThing* weapon,const C3DVector& pos,const C3DVector& dir,CHitParameters&) const{
 require(this==expected_target && location==&hit && &hitter==instigator && !weapon && pos.X==1 && pos.Y==2 && dir.X==1 && dir.Y==0);++checks;
}
class FixtureCreature : public CThingCreatureBase {
public:
 bool IsControlled(void) const {abort();}
 bool IsPlayerCharacter(void) const {abort();}
 float GetMaxPushingSpeed(const C3DVector &) const {abort();}
 float GetMaxWalkingSpeed(const C3DVector &) const {abort();}
 float GetMaxJoggingSpeed(const C3DVector &) const {abort();}
 float GetMaxRunningSpeed(const C3DVector &) const {abort();}
 float GetMaxSprintingSpeed(const C3DVector &) const {abort();}
 float GetMaxFlyingSpeed(const C3DVector &) const {abort();}
 float GetMaxHoverSpeedSlow(const C3DVector &) const {abort();}
 float GetMaxHoverSpeedMedium(const C3DVector &) const {abort();}
 float GetMaxHoverSpeedFast(const C3DVector &) const {abort();}
 float GetMaxAcceleration(void) const {abort();}
 bool IsToUnsheatheItemsAfterCutscenes(void) const {abort();}
};
int main(){
 Target target;Locations locations(target);FixtureCreature creature;CCombatActionBase::CStrikeEvent ev;event=&ev;instigator=&creature;expected_target=&target;Action action;
 Segment prev(C3DVector(0,0,0),C3DVector(0,2,0)),curr(C3DVector(2,0,0),C3DVector(2,2,0));
 unsigned cases=0;
 for(mode=0;mode<4;++mode)for(unsigned repeated=0;repeated<2;++repeated)for(unsigned present=0;present<2;++present)
 for(contact=0;contact<6;++contact)for(unsigned permitted=0;permitted<2;++permitted)for(unsigned timing=0;timing<2;++timing){
  calls=damage=actions=checks=normalised=0;omit_existing=repeated!=0;allow_action=permitted!=0;g_ProcessFramesRunningForOnHit=timing!=0;
  ev.StruckThingList.clear();action.prepare(&target);target.install(present?&locations:0);action.run(mode,prev,curr,target);
  unsigned max_calls=mode==3?4:(mode==0?2:1);bool possible=present&&!repeated;bool touched=possible&&contact>0&&contact<=max_calls;
  action.check(touched,permitted!=0,timing!=0);require(calls==(possible?(touched?contact:max_calls):0));require(damage==unsigned(touched&&mode!=1) && checks==damage && normalised==damage);
  require(actions==unsigned(touched&&permitted&&mode<2));require(ev.StruckThingList.size()==unsigned(touched));if(touched)require(ev.StruckThingList[0]==&target);++cases;
 }
 printf(FABLE_COMBAT_STRIKE_FIXTURE "_TEST PASS %u\n",cases);
}

CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
namespace std {template void vector<C3DVector>::push_back(const C3DVector&);}
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseObject::~CBaseObject() { }
bool CCombatActionBase::IsActionWithStrikeEventHelperName()const { abort(); }
bool CCombatActionBase::IsBlockCounter()const { abort(); }
bool CCombatActionBase::IsBlockable()const { abort(); }
bool CCombatActionBase::IsDecapitatingAttack()const { abort(); }
bool CCombatActionBase::IsKnockdownStrike()const { abort(); }
bool CCombatActionBase::IsMeleeFlourish()const { abort(); }
bool CCombatActionBase::IsMovementUsingPhysics()const { abort(); }
bool CCombatActionBase::IsUsingAnimationMovement()const { abort(); }
bool CCombatActionBase::IsVitalStrike()const { abort(); }
bool CCreatureActionBase::AllowsCombinationAnims()const { abort(); }
bool CCreatureActionBase::CanAnimationTransitionOut()const { abort(); }
bool CCreatureActionBase::IsMovementUsingPhysics()const { abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement()const { abort(); }
bool CCreatureActionBase::IsUsingForcedMovement()const { abort(); }
bool CCreatureActionBase::OverrideFaceWithDefault()const { abort(); }
bool CCreatureActionBase::WaitForMeshToLoad()const { abort(); }
bool CThing::PreOnKill() { abort(); }
bool CThingCreatureBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
bool CThingCreatureBase::SetActionForMelee(CCreatureAbilityDef const &) { abort(); }
CCreatureActionBase * CCombatActionBase::Clone()const { abort(); }
CTCWeaponTrail * CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long &)const { abort(); }
float CCreatureActionBase::GetActionSpeedParameter()const { abort(); }
float CCreatureActionBase::GetActionStartRunningTimeSeconds()const { abort(); }
float CCreatureActionBase::GetFrameUpdateTime()const { abort(); }
unsigned long CThingCreatureBase::GetPhonemeAnim(CCharString const &)const { abort(); }
void CCombatActionBase::FinishAction() { abort(); }
void CCombatActionBase::InitialiseActionMovement() { abort(); }
void CCombatActionBase::OnAnimationLoaded() { abort(); }
void CCombatActionBase::UpdateActionMoveToPos() { abort(); }
void CCreatureActionBase::FrameUpdate() { abort(); }
void CCreatureActionBase::InitialiseActionMovement() { abort(); }
void CCreatureActionBase::OnAnimationLoaded() { abort(); }
void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CThing::CreateFromDef(CThingBaseDef const &) { abort(); }
void CThing::OnDie() { abort(); }
void CThing::OnKill() { abort(); }
void CThing::OnSetInLimbo(bool) { abort(); }
CCombatActionBase::~CCombatActionBase() { }
CCreatureActionBase::~CCreatureActionBase() { }
CTCBase::~CTCBase() { }
bool CCombatActionBase::AllowsCombinationAnims()const { abort(); }
bool CCombatActionBase::IsActionReadyForInterruption()const { abort(); }
bool CCombatActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &)const { abort(); }
bool CCombatActionBase::IsStrikeAction()const { abort(); }
bool CCombatActionBase::IsStrikeEvent(long)const { abort(); }
bool CCombatActionBase::IsStrikeEventActive()const { abort(); }
bool CCombatActionBase::IsStrikeEventFinishedBeingActive()const { abort(); }
bool CCombatActionBase::IsToAlignWithGroundNormal()const { abort(); }
bool CCombatActionBase::IsToFaceTarget()const { abort(); }
bool CCombatActionBase::IsToFaceTargetAtStart()const { abort(); }
bool CCombatActionBase::IsToHitProneThings()const { abort(); }
bool CCombatActionBase::IsToPerformActionOnStrike()const { abort(); }
bool CCombatActionBase::IsToUseRotationInAnimation()const { abort(); }
bool CCreatureActionBase::IsAbleToBeAttacked()const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruption()const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &)const { abort(); }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName()const { abort(); }
bool CCreatureActionBase::IsAffectedByHaste()const { abort(); }
bool CCreatureActionBase::IsAffectedByHeroStats()const { abort(); }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras()const { abort(); }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance()const { abort(); }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement()const { abort(); }
bool CCreatureActionBase::IsBlockCounter()const { abort(); }
bool CCreatureActionBase::IsBlockable()const { abort(); }
bool CCreatureActionBase::IsClearingMovementVector()const { abort(); }
bool CCreatureActionBase::IsDecapitatingAttack()const { abort(); }
bool CCreatureActionBase::IsKnockdownStrike()const { abort(); }
bool CCreatureActionBase::IsMeleeFlourish()const { abort(); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority()const { abort(); }
bool CCreatureActionBase::IsPartOfComboChain()const { abort(); }
bool CCreatureActionBase::IsPhysicsPushableByHero()const { abort(); }
bool CCreatureActionBase::IsPlayHitResponse()const { abort(); }
bool CCreatureActionBase::IsPlayingAnimation()const { abort(); }
bool CCreatureActionBase::IsPreventingLookTurning()const { abort(); }
bool CCreatureActionBase::IsPreventingNormalMovement()const { abort(); }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage()const { abort(); }
bool CCreatureActionBase::IsQueuable()const { abort(); }
bool CCreatureActionBase::IsStrikeAction()const { abort(); }
bool CCreatureActionBase::IsStrikeEvent(long)const { abort(); }
bool CCreatureActionBase::IsStrikeEventActive()const { abort(); }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive()const { abort(); }
bool CCreatureActionBase::IsToCauseRecoil()const { abort(); }
bool CCreatureActionBase::IsToEvadeAllHits()const { abort(); }
bool CCreatureActionBase::IsToHaveEmptyHands()const { abort(); }
bool CCreatureActionBase::IsToReplaceItemIfRemoved()const { abort(); }
bool CCreatureActionBase::IsVitalStrike()const { abort(); }
bool CCreatureActionBase::PreventSneaking()const { abort(); }
bool CTCBase::HasFrameUpdate()const { abort(); }
bool CTCBase::IsComponentSerialisable()const { abort(); }
bool CTCBase::IsCopyable()const { abort(); }
bool CTCBase::IsDriver()const { abort(); }
bool CTCBase::IsFreeForDeletion()const { abort(); }
bool CTCBase::IsSerialisableForHeroState()const { abort(); }
bool CTCBase::IsSerialiseCreatable()const { abort(); }
bool CTCBase::Validate(CCharString &)const { abort(); }
bool CThing::ConstructAlreadyExistingThingFromLevelScript(char const *) { abort(); }
bool CThing::ConstructFromGameStateScript(char const *) { abort(); }
bool CThing::ConstructFromLevelScript(char const *) { abort(); }
bool CThing::DrawGetEditDrawInfo(float,CEditEngineDrawInfo *)const { abort(); }
bool CThing::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &)const { abort(); }
bool CThing::DrawGetThingDisplayInformation(CThingDrawInformation *)const { abort(); }
bool CThing::DrawIsDisplayingInformation()const { abort(); }
bool CThing::DrawIsDrawable()const { abort(); }
bool CThing::DrawIsEditDrawable()const { abort(); }
bool CThing::DrawIsInDrawList()const { abort(); }
bool CThing::DrawIsShowingFacingDirection()const { abort(); }
bool CThing::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
bool CThing::IsEntitySerialisable()const { abort(); }
bool CThing::IsFrameUpdated()const { abort(); }
bool CThing::IsToBePlacedInMap()const { abort(); }
bool CThing::OnCreate() { abort(); }
bool CThing::RenderUpdate(CInterpolationInfo const *) { abort(); }
bool CThing::SerialiseGameState(CPersistContext &) { abort(); }
bool CThing::ValidateThing(CCharString &)const { abort(); }
bool CThing::WorldUpdate() { abort(); }
bool CThingCreatureBase::AnimExists(CCharString const &,bool)const { abort(); }
bool CThingCreatureBase::IsNewAttackerGreaterThreat(CThingCreatureBase const &,CThingCreatureBase const &)const { abort(); }
bool CThingCreatureBase::IsWillable()const { abort(); }
bool CThingGameObject::DrawIsTargeted()const { abort(); }
bool CThingGameObject::IsCover()const { abort(); }
bool CThingGameObject::IsGameObject()const { abort(); }
bool CThingGameObject::IsIndestructible()const { abort(); }
bool CThingGameObject::IsUsingTriggerRadius()const { abort(); }
bool CThingPhysical::CanBlockNavigatingCreature()const { abort(); }
bool CThingPhysical::CanBlockUpperLevelNavigatingCreature()const { abort(); }
bool CThingPhysical::IsAffectedByDamage()const { abort(); }
bool CThingPhysical::IsCrop()const { abort(); }
bool CThingPhysical::IsFragile()const { abort(); }
bool CThingPhysical::IsHidden()const { abort(); }
bool CThingPhysical::IsSolidToThing(CThingPhysical const *)const { abort(); }
bool CThingPhysical::IsTargetedByPlayer(long)const { abort(); }
bool CThingPhysical::UseHighDetailQuadTree()const { abort(); }
C3DVector CCombatActionBase::GetActionMovementVector()const { abort(); }
C3DVector CCombatActionBase::GetNextPos()const { abort(); }
CCharString CCombatActionBase::GetStrikeEventHelperName()const { abort(); }
CCharString CCreatureActionBase::GetStrikeEventHelperName()const { abort(); }
CDefPointer<CMaterialDef const > CThingPhysical::PeekPMaterial()const { abort(); }
CSoundPair CThingCreatureBase::GetSoundPair(CCharString const &)const { abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &)const { abort(); }
CThing * CThing::GetThingStandingOn() { abort(); }
CThing const * CThing::GetThingStandingOn()const { abort(); }
float CCombatActionBase::GetDamageMultiplier()const { abort(); }
float CCombatActionBase::GetFrameUpdateTime()const { abort(); }
float CCombatActionBase::GetIsToFaceTargetCone()const { abort(); }
float CCombatActionBase::GetIsToFaceTargetMinDist()const { abort(); }
float CCombatActionBase::GetTotalTimeSeconds()const { abort(); }
float CCreatureActionBase::GetTotalTimeSeconds()const { abort(); }
float CThingGameObject::GetTriggerRadius()const { abort(); }
long CCombatActionBase::GetAnimDelayTime()const { abort(); }
long CCombatActionBase::GetAnimationIndex()const { abort(); }
long CCombatActionBase::GetAnimationTransitionInTime()const { abort(); }
long CCreatureActionBase::GetAnimDelayTime()const { abort(); }
long CCreatureActionBase::GetAnimationIndex()const { abort(); }
long CCreatureActionBase::GetAnimationTransitionInTime()const { abort(); }
long CCreatureActionBase::GetAnimationTransitionOutTime()const { abort(); }
long CThing::GetFloorMaterial()const { abort(); }
long CThingGameObject::GetMaterialOnHitByMelee()const { abort(); }
unsigned long CCombatActionBase::GetAnimExtraFlags()const { abort(); }
unsigned long CCreatureActionBase::GetAnimExtraFlags()const { abort(); }
unsigned long CThing::DrawGetPhysicsMesh()const { abort(); }
unsigned long CThing::GetChecksum()const { abort(); }
unsigned long CThingPhysical::GetProperties()const { abort(); }
void CBaseObject::Validate()const { abort(); }
void CClass::Save(CCharString &) { abort(); }
void CCombatActionBase::FrameUpdate() { abort(); }
void CCombatActionBase::Initialise() { abort(); }
void CCombatActionBase::OnBlowBlocked(bool) { abort(); }
void CCombatActionBase::PerformAction() { abort(); }
void CCombatActionBase::UpdateActionRunningTime() { abort(); }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CCreatureActionBase::FinishAction() { abort(); }
void CCreatureActionBase::Initialise() { abort(); }
void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
void CCreatureActionBase::SetHitter(CThing const &) { abort(); }
void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { abort(); }
void CTCBase::Copy(CTCBase const &) { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
void CThing::ConstructFromBinarySave(CMemoryDataInputStream &,CThing::CSerialiseInfo const &) { abort(); }
void CThing::CopyGameState(CThing const &) { abort(); }
void CThing::DrawUpdate(CInterpolationInfo const *) { abort(); }
void CThing::GetInfo(CThingInfo *)const { abort(); }
void CThing::InitialActivate() { abort(); }
void CThing::OnCollision(ECollideType,C3DVector const &,C3DVector const &,CThing *) { abort(); }
void CThing::OnInitialActivate() { abort(); }
void CThing::OnLevelUnload() { abort(); }
void CThing::OnNonKillingLevelUnload() { abort(); }
void CThing::SetAsDrawable(bool) { abort(); }
void CThing::SetPositionUsingBrain() { abort(); }
void CThing::SetThingStandingOn(CThing *) { abort(); }
void CThing::WorldUpdateBulletTime() { abort(); }
void CThingCreatureBase::OnHit(CHitParameters &) { abort(); }
void CThingGameObject::ForceAnim(CCharString const &,bool) { abort(); }
void CThingGameObject::ForceAnim(long,bool) { abort(); }
void CThingGameObject::OnHit(CHitParameters &) { abort(); }
void CThingGameObject::SetTriggerRadius(float) { abort(); }
void CThingPhysical::ClearTargetedByPlayer(long) { abort(); }
void CThingPhysical::ModifyHealth(float,bool) { abort(); }
void CThingPhysical::SetTargetedByPlayer(long) { abort(); }
