#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_SHOUT_AWE_UPDATE_PASS33
#define FABLE_RETAIL_MINION_CRIMINAL_UPDATE_PASS24
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROIMITATION
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_REACTIONHANDLERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
#include "engine/CTCTalk.h"
#include "fable_assert.h"


namespace {
typedef CAIStateGroup_OpinionReactionRoot Reaction;
typedef bool (Reaction::*Update)();
Update run;
template<Update update> struct Capture {
    struct Init { Init() { run=update; } };
    static Init init;
};
template<Update update> typename Capture<update>::Init Capture<update>::init;
template struct Capture<&Reaction::ShoutAweUpdate>;

template<class T> union Image { double align; unsigned char bytes[sizeof(T)]; };
Image<Reaction> state;
Image<CAIBrain> brain;
Image<CThingAICreature> actor;
Image<CTCTalk> speaker;
CCreatureActionBase* current;
int faces,queries,speeches,builds,actions,ends,face,talking,delay,speech,finalResult,errors;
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
inline bool CTCTalk::IsTalking() const {
    if (reinterpret_cast<const void*>(this)!=speaker.bytes) ++errors;
    return ((talking >> queries++) & 1)!=0;
}
inline EAIActionReturn Reaction::WaitForTextToLoadThenSpeak(const CCharString& s,NSpeechGainManager::EDialogueLayer layer)
{
    if (layer!=NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND || strcmp(contents(s),"TEXT_AI_OPINION_ACT_SHOUTING_PRAISE_AT_HERO")) ++errors;
    ++speeches;
    return EAIActionReturn(speech);
}
inline CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner,const CCharString& name,
    const CSoundPair& sound,bool a,bool b,bool c,long first,long last)
{
    if (reinterpret_cast<void*>(&owner)!=actor.bytes || strcmp(contents(name),"ST_OPINION_NEUTRAL_SHOUTING_WITH_HANDS_CUPPED")) ++errors;
    if (a||!b||c||first||last||sound.FirstSound||sound.LastSound) ++errors;
    current=this;++builds;
}
inline EAIActionReturn CAIStateGroupBase::AIAction_PerformActionTargetFace(const CCreatureActionBase& action,CIntelligentPointer<const CThing> target)
{
    if (&action!=current || target.GetPItem()!=reinterpret_cast<CBaseObject*>(state.bytes)) ++errors;
    return actions++<delay ? AI_ACTION_IN_PROGRESS : EAIActionReturn(finalResult);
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

// Exercise each fixture independently before passing the same state to the optimized update.
typedef EAIActionReturn (Reaction::*Say)(const CCharString&,NSpeechGainManager::EDialogueLayer);
typedef EAIActionReturn (CAIStateGroupBase::*Act)(const CCreatureActionBase&,CIntelligentPointer<const CThing>);
static bool (*exercise)(Reaction&);
template<Update turn,Say say,Act act> struct Fixture {
    static bool validate(Reaction& root) {
        face=1;speech=2;finalResult=2;
        if (!(root.*turn)() || reinterpret_cast<CTCTalk*>(speaker.bytes)->IsTalking()) return false;
        CCharString text("TEXT_AI_OPINION_ACT_SHOUTING_PRAISE_AT_HERO",-1);
        if ((root.*say)(text,NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND)!=AI_ACTION_FINISHED) return false;
        CIntelligentPointer<const CThing> target;
        target.SetPItem(reinterpret_cast<CBaseObject*>(state.bytes));
        CCharString name("ST_OPINION_NEUTRAL_SHOUTING_WITH_HANDS_CUPPED",-1);
        CCreatureAction_PlayAnimation anim(*reinterpret_cast<CThingAICreature*>(actor.bytes),name,CSoundPair(),false,true,false,0,0);
        return (root.*act)(anim,target)==AI_ACTION_FINISHED && !errors;
    }
    struct Init { Init() { exercise=validate; } };
    static Init init;
};
template<Update u,Say s,Act a> typename Fixture<u,s,a>::Init Fixture<u,s,a>::init;
template struct Fixture<&Reaction::TurnToFace,&Reaction::WaitForTextToLoadThenSpeak,&CAIStateGroupBase::AIAction_PerformActionTargetFace>;

int main()
{
    if (!run) return 2;
    pointer(state.bytes+4,brain.bytes);
    pointer(brain.bytes+24,actor.bytes);
    pointer(state.bytes+0x6b+4,state.bytes);
    actor.bytes[0x21]=0x80;
    std::pair<ETCInterfaceType,CTCBase*> entry[3];
    entry[0].first=ETCInterfaceType(1);
    entry[1].first=TCI_TALK;
    entry[1].second=reinterpret_cast<CTCBase*>(speaker.bytes);
    entry[2].first=ETCInterfaceType(23);
    pointer(actor.bytes+0x44,entry);
    pointer(actor.bytes+0x48,entry+3);
    pointer(actor.bytes+0x4c,entry+3);
    Reaction& root=*reinterpret_cast<Reaction*>(state.bytes);
    if (!exercise || !exercise(root) || ends!=1) return 3;
    for (face=0;face<2;++face)
    for (talking=0;talking<32;++talking)
    for (speech=0;speech<5;++speech)
    for (delay=0;delay<5;++delay)
    for (finalResult=0;finalResult<4;++finalResult) {
        faces=queries=speeches=builds=actions=ends=0;
        int expectedQueries=0,expectedActions=0,expectedSpeech=0;
        bool success=false;
        if (face) for(int i=0;i<=delay;++i) {
            ++expectedQueries;
            if (!(talking & (1<<i))) {
                ++expectedSpeech;
                if(speech!=2)break;
            }
            ++expectedActions;
            if(i==delay)success=finalResult==2;
        }
        bool result=(root.*run)();
        if(errors || faces!=1 || queries!=expectedQueries || speeches!=expectedSpeech ||
           actions!=expectedActions || builds!=actions || ends!=builds || result!=success) {
            printf("%d %d %d %d %d errors=%d actions=%d ends=%d\n",face,talking,speech,delay,finalResult,errors,actions,ends);
            return 1;
        }
    }
    puts("00985d50_TEST PASS");
    return 0;
}
