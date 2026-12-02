#define FABLE_RETAIL_ICICLE_LOOP_CTOR_DECL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
// 008de7a0 NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::FrameUpdate
// Leaf: ?FrameUpdate@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAEXXZ
// Flags: none
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CTCTrapBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultLoop.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultOutOf.h"
#include "engine/CreatureModes_IciclePoints.h"
#include "engine/NExplosiveTrailHelpers.h"
#include "engine/GFRandom.h"
#include "engine/GFLimit.h"
#include "stlport/fable_algorithm.h"
#include "stlport/position_algorithms.h"

#include "engine/CTCPhysicsBase.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault Mode;
typedef Mode::CIcicleData Data;
typedef std::vector<Data> Icicles;
typedef std::vector<C3DVector> Points;
struct Memory {
    unsigned long words[256];
    void* at(unsigned offset=0) { return reinterpret_cast<char*>(words)+offset; }
    void store(unsigned offset,void* p) { std::memcpy(at(offset),&p,sizeof(p)); }
};
static Memory mode, parent, definition, world, particle, target, physics, trap, trapComponent;
static unsigned long componentPair[2];
static C3DVector currentPosition;
static int actionCode, player, tracking, trapResult, immune, triggered, rotated, resets, opened;
static bool isOpen;
static int frames, installs, randoms, emissions, traps, kills, scenario;
static unsigned long seed;
static bool produce;
static C3DVector emitted;
static void check(bool ok,int line) {
    if (!ok) { std::printf("case %d line %d\n",scenario,line); std::exit(1); }
}
#define CHECK(x) check((x),__LINE__)
CBaseIntelligentPointer::CBaseIntelligentPointer(): PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return reinterpret_cast<CBaseObject*>(PData);}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {PData=reinterpret_cast<CBaseObjectPointer*>(p);}
Data::CIcicleData() : EffectTimer(0),TrapTimer(-1) {}
long CMainGameComponent::ConstantFPS=2;
void CTCCreatureModeManager::CModeBase::FrameUpdate() { CHECK(this==mode.at()); ++frames; }
CWorld& CTCCreatureModeManager::CModeBase::GetWorld()const { CHECK(this==mode.at()); return *static_cast<CWorld*>(world.at()); }
unsigned long* CWorld::GetWorldSeed()const { CHECK(this==world.at()); return &seed; }
unsigned long FABLE_FASTCALL GFRandom(unsigned long n,unsigned long* p) { CHECK(n>0 && p==&seed); ++randoms; return seed%n; }
const C3DVector& CThing::GetPos()const { CHECK(this==target.at()); return currentPosition; }
CCharString::CCharString(const char* text,long length):PStringData(0) { CHECK(*text==0 && length==-1); }
CCharString::~CCharString() {}
CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long id,const C3DVector& p,bool option) {
    CHECK(id==102 && !option); emitted=p; ++emissions;
    return produce?static_cast<CThing*>(particle.at()):0;
}
CThingObject* FABLE_FASTCALL CThingObject::Create(long id,const C3DVector& pos,long owner,const CRightHandedSet* set,unsigned long flags,const CCharString&) {
    CHECK(id==103 && !set && !flags && owner==player && pos.X==-100); ++traps; return trapResult?static_cast<CThingObject*>(trap.at()):0;
}
void CThing::Kill(bool now) { CHECK(now && this==particle.at()); ++kills; }
void FABLE_FASTCALL NExplosiveTrailHelpers::RandomiseThingOrientationAroundDirection(CThing& thing,const C3DVector& v) { CHECK(&thing==trap.at() && v.X==1 && v.Y==0 && v.Z==0); ++rotated; }
void CTCTrapBase::ManualReset() { CHECK(this==trapComponent.at() && trapComponent.words[0x5c/4]==4); ++resets; }
void CTCTrapBase::ManualTrigger() { CHECK(this==trapComponent.at()); ++triggered; }
bool CTCTrapBase::IsOpen()const { CHECK(this==trapComponent.at()); ++opened; return isOpen; }
void CTCTrapBase::SetThingAsImmune(CThing& owner) { CHECK(this==trapComponent.at() && &owner==parent.at()); ++immune; }
CCreatureAction_IceTrollIcicleAssaultOutOf::CCreatureAction_IceTrollIcicleAssaultOutOf(CThingCreatureBase& owner):CCombatActionBase(owner,150,CSoundPair(0)) { actionCode=2; }
CCombatActionBase::CCombatActionBase(CThingCreatureBase& owner,long priority,const CSoundPair& sound) { CHECK(sound.FirstSound==0 && sound.LastSound==0); CHECK(&owner==parent.at() && priority==150); actionCode=1; }
CCombatActionBase::~CCombatActionBase() {}
CCreatureActionBase* CCreatureAction_IceTrollIcicleAssaultLoop::Clone()const {std::abort();return 0;}
void CCreatureAction_IceTrollIcicleAssaultLoop::Initialise() { std::abort(); }
bool CCreatureAction_IceTrollIcicleAssaultLoop::IsStrikeAction()const {return false;}
CCreatureActionBase* CCreatureAction_IceTrollIcicleAssaultOutOf::Clone()const {std::abort();return 0;}
void CCreatureAction_IceTrollIcicleAssaultOutOf::Initialise() { std::abort(); }
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) { CHECK(this==parent.at()); ++installs; return true; }
template void std::vector<Data>::push_back(const Data&);
template std::vector<Data>::iterator std::vector<Data>::erase(std::vector<Data>::iterator);
CCreatureActionBase::~CCreatureActionBase() {}
void CCombatActionBase::PerformAction() { std::abort(); }
CCreatureActionBase* CCombatActionBase::Clone() const { std::abort(); return 0; }
void CCreatureActionBase::EditUpdate(float) { std::abort(); }
void CCreatureActionBase::FinishAction() { std::abort(); }
bool CCreatureActionBase::IsPlayingAnimation() const { std::abort(); return 0; }
long CCreatureActionBase::GetAnimDelayTime() const { std::abort(); return 0; }
long CCreatureActionBase::GetAnimationIndex() const { std::abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionInTime() const { std::abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { std::abort(); return 0; }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { std::abort(); return 0; }
void CCreatureActionBase::Initialise() { std::abort(); }
bool CCreatureActionBase::IsStrikeEvent(long) const { std::abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventActive() const { std::abort(); return 0; }
bool CCreatureActionBase::IsStrikeAction() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPartOfComboChain() const { std::abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { std::abort(); return 0; }
bool CCreatureActionBase::IsVitalStrike() const { std::abort(); return 0; }
bool CCreatureActionBase::IsKnockdownStrike() const { std::abort(); return 0; }
bool CCreatureActionBase::IsBlockCounter() const { std::abort(); return 0; }
bool CCreatureActionBase::IsMeleeFlourish() const { std::abort(); return 0; }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { std::abort(); return 0; }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { std::abort(); return CCharString(""); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { std::abort(); return 0; }
void CCreatureActionBase::OnFrameUpdate(float) { std::abort(); }
bool CCreatureActionBase::IsQueuable() const { std::abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruption() const { std::abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const { std::abort(); return 0; }
bool CCreatureActionBase::IsBlockable() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHaste() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHeroStats() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { std::abort(); return 0; }
bool CCreatureActionBase::IsClearingMovementVector() const { std::abort(); return 0; }
bool CCreatureActionBase::IsToHaveEmptyHands() const { std::abort(); return 0; }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { std::abort(); return 0; }
void CCreatureActionBase::SetHitter(const CThing &) { std::abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { std::abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { std::abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { std::abort(); return 0; }
float CCreatureActionBase::GetTotalTimeSeconds() const { std::abort(); return 0; }
bool CCreatureActionBase::IsToEvadeAllHits() const { std::abort(); return 0; }
bool CCreatureActionBase::IsToCauseRecoil() const { std::abort(); return 0; }
bool CCreatureActionBase::IsAbleToBeAttacked() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPlayHitResponse() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPreventingNormalMovement() const { std::abort(); return 0; }
bool CCreatureActionBase::IsPreventingLookTurning() const { std::abort(); return 0; }
void CCreatureActionBase::OnBlowBlocked(bool) { std::abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { std::abort(); }
void CCreatureActionBase::UpdateActionRunningTime() { std::abort(); }
bool CCreatureActionBase::IsDecapitatingAttack() const { std::abort(); return 0; }
bool CCreatureActionBase::PreventSneaking() const { std::abort(); return 0; }
void CCreatureActionBase::FrameUpdate() { std::abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement() const { std::abort(); return 0; }
bool CCreatureActionBase::IsUsingForcedMovement() const { std::abort(); return 0; }
bool CCreatureActionBase::IsMovementUsingPhysics() const { std::abort(); return 0; }
void CCreatureActionBase::UpdateActionMoveToPos() { std::abort(); }
void CCreatureActionBase::InitialiseActionMovement() { std::abort(); }
float CCreatureActionBase::GetFrameUpdateTime() const { std::abort(); return 0; }
float CCreatureActionBase::GetActionSpeedParameter() const { std::abort(); return 0; }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { std::abort(); return 0; }
bool CCreatureActionBase::OverrideFaceWithDefault() const { std::abort(); return false; }
bool CCreatureActionBase::AllowsCombinationAnims() const { std::abort(); return false; }
bool CCreatureActionBase::CanAnimationTransitionOut() const { std::abort(); return false; }
void CCreatureActionBase::OnAnimationLoaded() { std::abort(); }
bool CCreatureActionBase::WaitForMeshToLoad() const { std::abort(); return false; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { std::abort(); }

bool CCombatActionBase::AllowsCombinationAnims() const { std::abort(); return false; }
void CCombatActionBase::FinishAction() { std::abort(); }
void CCombatActionBase::FrameUpdate() { std::abort(); }
C3DVector CCombatActionBase::GetActionMovementVector() const { std::abort(); return C3DVector(0,0,0); }
long CCombatActionBase::GetAnimDelayTime() const { std::abort(); return 0; }
unsigned long CCombatActionBase::GetAnimExtraFlags() const { std::abort(); return 0; }
long CCombatActionBase::GetAnimationIndex() const { std::abort(); return 0; }
long CCombatActionBase::GetAnimationTransitionInTime() const { std::abort(); return 0; }
float CCombatActionBase::GetDamageMultiplier() const { std::abort(); return 0; }
float CCombatActionBase::GetFrameUpdateTime() const { std::abort(); return 0; }
float CCombatActionBase::GetIsToFaceTargetCone() const { std::abort(); return 0; }
float CCombatActionBase::GetIsToFaceTargetMinDist() const { std::abort(); return 0; }
C3DVector CCombatActionBase::GetNextPos() const { std::abort(); return C3DVector(0,0,0); }
CCharString CCombatActionBase::GetStrikeEventHelperName() const { std::abort(); return CCharString("",-1); }
float CCombatActionBase::GetTotalTimeSeconds() const { std::abort(); return 0; }
CTCWeaponTrail* CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long&) const { std::abort(); return 0; }
void CCombatActionBase::Initialise() { std::abort(); }
void CCombatActionBase::InitialiseActionMovement() { std::abort(); }
bool CCombatActionBase::IsActionReadyForInterruption() const { std::abort(); return false; }
bool CCombatActionBase::IsActionReadyForInterruptionByMovement(C3DVector const&) const { std::abort(); return false; }
bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { std::abort(); return false; }
bool CCombatActionBase::IsBlockCounter() const { std::abort(); return false; }
bool CCombatActionBase::IsBlockable() const { std::abort(); return false; }
bool CCombatActionBase::IsDecapitatingAttack() const { std::abort(); return false; }
bool CCombatActionBase::IsKnockdownStrike() const { std::abort(); return false; }
bool CCombatActionBase::IsMeleeFlourish() const { std::abort(); return false; }
bool CCombatActionBase::IsMovementUsingPhysics() const { std::abort(); return false; }
bool CCombatActionBase::IsStrikeAction() const { std::abort(); return false; }
bool CCombatActionBase::IsStrikeEvent(long) const { std::abort(); return false; }
bool CCombatActionBase::IsStrikeEventActive() const { std::abort(); return false; }
bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { std::abort(); return false; }
bool CCombatActionBase::IsToAlignWithGroundNormal() const { std::abort(); return false; }
bool CCombatActionBase::IsToFaceTarget() const { std::abort(); return false; }
bool CCombatActionBase::IsToFaceTargetAtStart() const { std::abort(); return false; }
bool CCombatActionBase::IsToHitProneThings() const { std::abort(); return false; }
bool CCombatActionBase::IsToPerformActionOnStrike() const { std::abort(); return false; }
bool CCombatActionBase::IsToUseRotationInAnimation() const { std::abort(); return false; }
bool CCombatActionBase::IsUsingAnimationMovement() const { std::abort(); return false; }
bool CCombatActionBase::IsVitalStrike() const { std::abort(); return false; }
void CCombatActionBase::OnAnimationLoaded() { std::abort(); }
void CCombatActionBase::OnBlowBlocked(bool) { std::abort(); }
void CCombatActionBase::UpdateActionMoveToPos() { std::abort(); }
void CCombatActionBase::UpdateActionRunningTime() { std::abort(); }


int main() {
    typedef CCreatureAction_IceTrollIcicleAssaultLoop Action;
    struct Storage { unsigned long before; unsigned long words[(sizeof(Action)+3)/4]; unsigned long after; };
    for (unsigned fill=0;fill<256;++fill) {
        Storage area; std::memset(&area,fill,sizeof(area));
        unsigned long guard=area.before;
        actionCode=0;
        Action* action=new(area.words) Action(*static_cast<CThingCreatureBase*>(parent.at()));
        CHECK(actionCode==1 && action==static_cast<void*>(area.words));
        CHECK(!static_cast<CCreatureActionBase*>(action)->IsStrikeAction());
        CHECK(area.before==guard && area.after==guard);
        action->~Action(); ++scenario;
    }
    std::printf("008e4500_TEST PASS %d\n",scenario); return 0;
}
