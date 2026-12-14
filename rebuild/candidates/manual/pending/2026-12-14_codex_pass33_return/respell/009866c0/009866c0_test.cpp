#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "009866c0.cpp"

namespace {
typedef CAIStateGroup_OpinionReactionRoot Reaction;
typedef bool (Reaction::*Update)();
Update run;
template<Update update> struct Capture {
    struct Init { Init() { run=update; } };
    static Init init;
};
template<Update update> typename Capture<update>::Init Capture<update>::init;
template struct Capture<&Reaction::PointUpdate>;

template<class T> union Image { double align; unsigned char bytes[sizeof(T)]; };
Image<Reaction> state;
Image<CAIBrain> brain;
Image<CThingAICreature> actor;
Image<CThingSearchTools> tools;
C3DVector location;
CCreatureActionBase* current;
int faces,queries,speeches,builds,actions,ends,face,nearby,filters,speech,finalResult,errors;
const char* contents(const CCharString& s) {
    const char* raw; memcpy(&raw,&s,4); return raw;
}
void pointer(unsigned char* p,void* value) { memcpy(p,&value,4); }
}

inline CCharString::CCharString():PStringData(0) {}
inline CCharString::CCharString(const char* text,long n):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) { if(n!=-1) ++errors; }
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) {}
inline CCharString::~CCharString() {}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate() const {abort();}
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {return reinterpret_cast<CBaseObject*>(PData);}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){PData=reinterpret_cast<CBaseObjectPointer*>(p);}

inline bool Reaction::TurnToFace() { ++faces;return face!=0; }
inline const C3DVector& CThing::GetPos() const {
    if((const void*)this!=actor.bytes) ++errors;
    return location;
}
inline const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const {
    return *reinterpret_cast<CThingSearchTools*>(tools.bytes);
}
typedef CThingFilter_IsAICreatureMatchingTypeAndFactionNearby Matching;
inline Matching::CThingFilter_IsAICreatureMatchingTypeAndFactionNearby(const CThingAICreature& subject,float distance,bool restrictAngle) {
    if((const void*)&subject!=actor.bytes || distance!=5 || !restrictAngle) ++errors;
    MaxSqDist=distance*distance; ++filters;
}
template<class Filter,class T> bool CThingSearchTools::GetPFirstThingInRoughArea(
    const C2DBoxI& area,const Filter& filter,T** output) const {
    long x=(long)location.X,y=(long)location.Y;
    if((const void*)this!=tools.bytes || filter.MaxSqDist!=25 || !output ||
       area.TLX!=x-5 || area.TLY!=y-5 || area.BRX!=x+5 || area.BRY!=y+5) ++errors;
    *output=nearby?reinterpret_cast<T*>(actor.bytes):0;
    ++queries;
    return nearby!=0;
}
inline EAIActionReturn Reaction::WaitForTextToLoadThenSpeak(const CCharString& s,NSpeechGainManager::EDialogueLayer layer)
{
    if (layer!=NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND || strcmp(contents(s),"TEXT_AI_OPINION_ACT_COMMENT_ABOUT_HERO_AWE")) ++errors;
    ++speeches;
    return EAIActionReturn(speech);
}
inline CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner,const CCharString& name,
    const CSoundPair& sound,bool a,bool b,bool c,long first,long last)
{
    if (reinterpret_cast<void*>(&owner)!=actor.bytes || strcmp(contents(name),nearby?"ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND":"ST_OPINION_NEUTRAL_POINT_AT")) ++errors;
    if (a||!b||c||first||last||sound.FirstSound||sound.LastSound) ++errors;
    current=this;++builds;
}
inline EAIActionReturn CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase& action,CIntelligentPointer<const CThing> target,bool repeat)
{
    if (repeat || &action!=current || target.GetPItem()!=reinterpret_cast<CBaseObject*>(state.bytes)) ++errors;
    ++actions; return EAIActionReturn(finalResult);
}
inline CCreatureActionBase::~CCreatureActionBase(){if (this!=current) ++errors; ++ends;current=0;}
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
inline void CCreatureAction_PlayAnimation::PerformAction(){abort();}
inline void CCreatureAction_PlayAnimation::FrameUpdate(){abort();}
inline bool CCreatureAction_PlayAnimation::IsUsingAnimationMovement() const {abort();}
inline bool CCreatureAction_PlayAnimation::IsMovementUsingPhysics() const {abort();}
inline void CCreatureAction_PlayAnimation::FinishAction(){abort();}
inline bool CCreatureAction_PlayAnimation::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const {abort();}
inline CCreatureActionBase* CCreatureAction_PlayAnimation::Clone() const {abort();}

int main()
{
    if (!run) return 2;
    pointer(state.bytes+4,brain.bytes);
    pointer(brain.bytes+24,actor.bytes);
    pointer(state.bytes+0x6b+4,state.bytes);
    Reaction& root=*reinterpret_cast<Reaction*>(state.bytes);
    unsigned checks=0;
    for(int point=0;point<64;++point)
    for(face=0;face<2;++face)
    for(nearby=0;nearby<2;++nearby)
    for(speech=0;speech<5;++speech)
    for(finalResult=0;finalResult<5;++finalResult) {
        location.X=(point-32)*1.75f; location.Y=(16-point)*5.25f; location.Z=100;
        faces=queries=filters=speeches=builds=actions=ends=0;
        bool result=(root.*run)();
        const int started=face && speech==2;
        if(errors || faces!=1 || queries!=face || filters!=face || speeches!=face ||
           builds!=started || actions!=started || ends!=started || result!=(started && finalResult==2)) {
            printf("case %u errors %d\n",checks,errors); return 1;
        }
        ++checks;
    }
    printf("%u pointing and friend search cases\n009866c0_TEST PASS\n",checks);
    return 0;
}
