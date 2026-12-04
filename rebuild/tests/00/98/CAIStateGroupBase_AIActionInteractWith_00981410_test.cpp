#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD
#define FABLE_RETAIL_CAISTATEGROUPBASE_CAIFILTERBASE_RESTORE_PROTECTED
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NEARBYDIRECTED
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTCTARGETINGBASE_ATTACK
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
// Leaf: ?AIAction_InteractWith@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@VCThingAICreature@@@@VCCharString@@H_N@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISPOSINVIEWANGLE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_INTERACTWITH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS_REMOVEEVENTS
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_GETMAGNITUDEANDNORMALISE
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_IS_THING_DEAD_DECL_ONLY
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_MOVETOTHINGPROXIMITY_PASS29
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#include "fable_compiler.h"
#include <math.h>
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAnimFilterAnyGroup.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CWorld.h"
#include "engine/ENavigatorReturn.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/campfire_types.h"
#include "engine/CTCLook.h"
#include "engine/C2DVector.h"
#include "engine/GFSqr.h"

#include "engine/CVillagerInteractionsDef.h"
#include "engine/NEntityEvents_CEventVillagerInteraction.h"

#include "engine/CTCCreatureModeManager.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CCombatManager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned handleDestroys, stringDestroys, animCalls, nameLookups, stoppingChecks;
static unsigned long definitionStorage[(sizeof(CVillagerInteractionsDef)+3)/4];
static unsigned long managerStorage[(sizeof(CGameDefinitionManager)+3)/4];
static CThingAICreature* activeTarget;
static bool stopNow, bothAnimations;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++handleDestroys; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    PData=reinterpret_cast<CBaseObjectPointer*>(item);
}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& s) : PStringData(s.PStringData) {}
CCharString::~CCharString() { ++stringDestroys; }

class InteractionFixtureState : public CAIStateGroupBase {
public:
    using CAIStateGroupBase::AIAction_InteractWith;
};
static bool earlyFailure(bool deleted) {
    unsigned long stateStorage[(sizeof(InteractionFixtureState)+3)/4]={0};
    unsigned long creatureStorage[(sizeof(CThingAICreature)+3)/4]={0};
    InteractionFixtureState* state=reinterpret_cast<InteractionFixtureState*>(stateStorage);
    CIntelligentPointer<CThingAICreature> target;
    if (deleted) {
        reinterpret_cast<unsigned char*>(creatureStorage)[0x91]=1;
        target.SetPItem(reinterpret_cast<CThingAICreature*>(creatureStorage));
    }
    CCharString id;
    unsigned beforeHandles=handleDestroys, beforeStrings=stringDestroys;
    EAIActionReturn result=state->AIAction_InteractWith(ACTION_REPEAT_CALLBACK,target,id,0,false);
    return result==AI_ACTION_FAILED && handleDestroys==beforeHandles+1 && stringDestroys==beforeStrings+1;
}
static bool activeFailure(bool stop, bool animated) {
    unsigned long stateStorage[(sizeof(InteractionFixtureState)+3)/4]={0};
    unsigned long personStorage[(sizeof(CThingAICreature)+3)/4]={0};
    unsigned long actorStorage[(sizeof(CThingAICreature)+3)/4]={0};
    unsigned long brainStorage[(sizeof(CAIBrain)+3)/4]={0};
    InteractionFixtureState* state=reinterpret_cast<InteractionFixtureState*>(stateStorage);
    CAIBrain* brain=reinterpret_cast<CAIBrain*>(brainStorage);
    CThingAICreature* actor=reinterpret_cast<CThingAICreature*>(actorStorage);
    activeTarget=reinterpret_cast<CThingAICreature*>(personStorage);
    memcpy(reinterpret_cast<unsigned char*>(state)+4,&brain,sizeof(brain));
    memcpy(reinterpret_cast<unsigned char*>(brain)+0x18,&actor,sizeof(actor));
    memset(definitionStorage,0,sizeof(definitionStorage));
    definitionStorage[1]=2;
    definitionStorage[0x3c/4]=7; definitionStorage[0x40/4]=8;
    animCalls=nameLookups=stoppingChecks=0;
    stopNow=stop; bothAnimations=animated;
    CIntelligentPointer<CThingAICreature> target;
    target.SetPItem(activeTarget);
    CCharString id;
    EAIActionReturn result=state->AIAction_InteractWith(ACTION_REPEAT_CALLBACK,target,id,23,true);
    return result==(stop?AI_ACTION_TERMINATE_PROCESS:AI_ACTION_FAILED)
        && stoppingChecks==1 && animCalls==(animated?2U:1U)
        && nameLookups==animCalls && definitionStorage[1]==2;
}
int main() {
    if (!earlyFailure(false) || !earlyFailure(true)) return 1;
    for(unsigned i=0;i<4;++i)
        if(!activeFailure((i&1)!=0,(i&2)!=0)) return 2;
    puts("00981410_TEST PASS");
    return 0;
}
// Fixture dependency behavior.
extern const float DELTA_NOTIONAL_ZERO=0.000001f;
CCharString CDefStringTable::GetString(long index)const { if(index!=long(7+nameLookups)) abort(); ++nameLookups; return CCharString(); }
CDefStringTable GDefStringTable;
CAnimFilterBase * CAnimFilterAnyGroup::Clone(void)const { abort(); }
bool CAnimFilterAnyGroup::operator()(CAnimationEntry const &)const { abort(); }
bool NEntityEvents::CEventBase::IsReadyToDie(void)const { abort(); }
long NEntityEvents::CEventBase::GetLifeTime(void)const { abort(); }
void NEntityEvents::CEventBase::OnAdd(CTCEntityEvents const &) { abort(); }
NEntityEvents::CEventBase::~CEventBase(void) { abort(); }
CCreatureActionBase::~CCreatureActionBase(void) { abort(); }
template<> template<> void std::list<CCountedPointer<NEntityEvents::CEventBase>,std::allocator<CCountedPointer<NEntityEvents::CEventBase> > >::remove_if<NEntityEvents::CConvFilterToCP<NEntityEvents::CIsEventOfType> >(NEntityEvents::CConvFilterToCP<NEntityEvents::CIsEventOfType>) { abort(); }
long NEntityEvents::CEventVillagerInteraction::GetLifeTime(void)const { abort(); }
NEntityEvents::EEventType NEntityEvents::CEventVillagerInteraction::GetType(void)const { abort(); }
NEntityEvents::CEventVillagerInteraction::~CEventVillagerInteraction(void) { abort(); }
CDefPointer<CDefClassBase const > CDefinitionManager::GetPDefFromInstantiationName(CCharString const &)const {
    if(this!=reinterpret_cast<CGameDefinitionManager*>(managerStorage)) abort();
    CDefPointer<CDefClassBase const> definition;
    definition.Reset(reinterpret_cast<CVillagerInteractionsDef*>(definitionStorage));
    return definition;
}
CCombatantInfo const & CCombatManager::GetCombatantInfo(CThingCreatureBase const &)const { abort(); }
CCombatManager const & CThingCreatureBase::GetCombatManager(void)const { abort(); }
bool CThingCreatureBase::IsAbleToStrafe(void)const { abort(); }
bool CThingCreatureBase::IsInMeleeAsAttacker(void)const { abort(); }
bool CThingCreatureBase::IsInMelee(void)const { abort(); }
CTCCreatureModeManager::CModeBase & CTCCreatureModeManager::GetCurrentMode(void)const { abort(); }
void CAIBrain::SetOutput(CBrainOutput const &) { abort(); }
void CBrainOutput::SetAsLookAtThing(CThing const &,long) { abort(); }
C3DVector const & CThingPhysical::PeekPos(void)const { abort(); }
CBrainOutput::CBrainOutput(void) : Types(0), LookFlags(0) { abort(); }
bool CThingCreatureBase::IsPerformingAnyAction(void)const { abort(); }
CTCCreatureNavigation::CCreatureNavOutput CTCCreatureNavigation::GetNextNavPosOnRoute(CNavigationInput const &,bool,bool,bool,bool,bool) { abort(); }
C3DVector const & CTCCreatureNavigation::GetCurrentDestination(void)const { abort(); }
bool CTCCreatureNavigation::IsNewDestinationGoingToResetNavigation(C3DVector const &,float)const { abort(); }
C3DVector const & CThing::GetPos(void)const { abort(); }
bool CTCLook::TrackNearestInterestingThing(bool) { abort(); }
bool CAIStateGroupBase::IsStopping(void)const {
    ++stoppingChecks;
    reinterpret_cast<unsigned char*>(activeTarget)[0x91]=1;
    return stopNow;
}
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(CCreatureActionBase const &,bool) { abort(); }
CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase &creature,CAnimationEntry const &,CSoundPair const &,bool,bool,bool,long,long) { abort(); }
CAnimationEntry const & CThingCreatureBase::GetAnimFromName(CCharString const &,long)const { abort(); }
float C3DVector::GetMagnitudeAndNormalise(void) { abort(); }
EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat,CIntelligentPointer<CThing const >,long,float) { abort(); }
bool CThingCreatureBase::IsPosInViewAngle(C3DVector const &,float,bool,bool)const { abort(); }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetFocalPos(float)const { abort(); }
void CTCEntityEvents::AddEvent(NEntityEvents::CEventBase *) { abort(); }
long __fastcall CWorld::GetFrame(void) { abort(); }
bool CThingCreatureBase::HasAnim(CCharString const &,CAnimFilterBase const &)const {
    if ((this==activeTarget)!=(animCalls==1)) abort();
    ++animCalls; return bothAnimations;
}
CGameDefinitionManager const & CAIStateGroupBase::PeekDefinitionManager(void)const { return *reinterpret_cast<CGameDefinitionManager*>(managerStorage); }

bool CCreatureActionBase::WaitForMeshToLoad(void)const { abort(); }
void CCreatureActionBase::OnAnimationLoaded(void) { abort(); }
bool CCreatureActionBase::CanAnimationTransitionOut(void)const { abort(); }
bool CCreatureActionBase::AllowsCombinationAnims(void)const { abort(); }
bool CCreatureActionBase::OverrideFaceWithDefault(void)const { abort(); }
float CCreatureActionBase::GetActionStartRunningTimeSeconds(void)const { abort(); }
float CCreatureActionBase::GetActionSpeedParameter(void)const { abort(); }
float CCreatureActionBase::GetFrameUpdateTime(void)const { abort(); }
void CCreatureActionBase::InitialiseActionMovement(void) { abort(); }
void CCreatureActionBase::UpdateActionMoveToPos(void) { abort(); }
bool CCreatureActionBase::IsMovementUsingPhysics(void)const { abort(); }
bool CCreatureActionBase::IsUsingForcedMovement(void)const { abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement(void)const { abort(); }
void CCreatureActionBase::FrameUpdate(void) { abort(); }
bool CCreatureActionBase::PreventSneaking(void)const { abort(); }
bool CCreatureActionBase::IsDecapitatingAttack(void)const { abort(); }
void CCreatureActionBase::UpdateActionRunningTime(void) { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd(void) { abort(); }
void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
bool CCreatureActionBase::IsPreventingLookTurning(void)const { abort(); }
bool CCreatureActionBase::IsPreventingNormalMovement(void)const { abort(); }
bool CCreatureActionBase::IsPlayHitResponse(void)const { abort(); }
bool CCreatureActionBase::IsAbleToBeAttacked(void)const { abort(); }
bool CCreatureActionBase::IsToCauseRecoil(void)const { abort(); }
bool CCreatureActionBase::IsToEvadeAllHits(void)const { abort(); }
float CCreatureActionBase::GetTotalTimeSeconds(void)const { abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &)const { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitter(CThing const &) { abort(); }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage(void)const { abort(); }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras(void)const { abort(); }
bool CCreatureActionBase::IsToReplaceItemIfRemoved(void)const { abort(); }
bool CCreatureActionBase::IsToHaveEmptyHands(void)const { abort(); }
bool CCreatureActionBase::IsClearingMovementVector(void)const { abort(); }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement(void)const { abort(); }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance(void)const { abort(); }
bool CCreatureActionBase::IsPhysicsPushableByHero(void)const { abort(); }
bool CCreatureActionBase::IsAffectedByHeroStats(void)const { abort(); }
bool CCreatureActionBase::IsAffectedByHaste(void)const { abort(); }
bool CCreatureActionBase::IsBlockable(void)const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &)const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruption(void)const { abort(); }
bool CCreatureActionBase::IsQueuable(void)const { abort(); }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority(void)const { abort(); }
CCharString CCreatureActionBase::GetStrikeEventHelperName(void)const { abort(); }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName(void)const { abort(); }
bool CCreatureActionBase::IsMeleeFlourish(void)const { abort(); }
bool CCreatureActionBase::IsBlockCounter(void)const { abort(); }
bool CCreatureActionBase::IsKnockdownStrike(void)const { abort(); }
bool CCreatureActionBase::IsVitalStrike(void)const { abort(); }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive(void)const { abort(); }
bool CCreatureActionBase::IsPartOfComboChain(void)const { abort(); }
bool CCreatureActionBase::IsStrikeAction(void)const { abort(); }
bool CCreatureActionBase::IsStrikeEventActive(void)const { abort(); }
bool CCreatureActionBase::IsStrikeEvent(long)const { abort(); }
void CCreatureActionBase::Initialise(void) { abort(); }
unsigned long CCreatureActionBase::GetAnimExtraFlags(void)const { abort(); }
long CCreatureActionBase::GetAnimationTransitionOutTime(void)const { abort(); }
long CCreatureActionBase::GetAnimationTransitionInTime(void)const { abort(); }
long CCreatureActionBase::GetAnimationIndex(void)const { abort(); }
long CCreatureActionBase::GetAnimDelayTime(void)const { abort(); }
bool CCreatureActionBase::IsPlayingAnimation(void)const { abort(); }
void CCreatureActionBase::FinishAction(void) { abort(); }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CBaseObject::Validate(void)const { abort(); }
CNavigationInput::CNavigationInput(void) {}
bool CCreatureAction_PlayAnimation::IsMovementUsingPhysics(void)const { abort(); }
bool CCreatureAction_PlayAnimation::IsUsingAnimationMovement(void)const { abort(); }
void CCreatureAction_PlayAnimation::FrameUpdate(void) { abort(); }
bool CCreatureAction_PlayAnimation::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras(void)const { abort(); }
CCreatureActionBase * CCreatureAction_PlayAnimation::Clone(void)const { abort(); }
void CCreatureAction_PlayAnimation::FinishAction(void) { abort(); }
void CCreatureAction_PlayAnimation::PerformAction(void) { abort(); }
CBaseObject::CBaseObject(void) {}
CWideString::CWideString(void) {}
CWideString::~CWideString(void) {}

CBaseClass::CBaseClass() {}
CBaseObject::~CBaseObject() {}

CBaseClass::~CBaseClass() {}

// These branches belong to the separate flee and navigation actions in this compiland.
// Any unexpected entry during the interaction scenarios fails the fixture immediately.
void CTCCreatureNavigation::SetPThingToNotAvoid(const CThing*) { abort(); }
EAIActionReturn CAIStateGroupBase::AIAction_PerformAction(const CCreatureActionBase&) { abort(); }
bool CTCCreatureNavigation::GetNearbyDirectedPosition(
    const C3DVector&, float, const C3DVector&, float, C3DVector&) const { abort(); }

