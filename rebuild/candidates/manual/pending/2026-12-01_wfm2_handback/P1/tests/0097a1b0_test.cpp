// Leaf: ?MoveFromCoverToFiringPosition@CAIStateGroup_CreatureTakeCover@@AAE_NABVC3DVector@@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Flags:
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_FIREBALL_MAGNITUDE_HELPER_PASS30
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_ADVANCE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TAKECOVER
#define FABLE_RETAIL_CAISTATEGROUP_CREATURETAKECOVER_ISRUNNABLELEAF
#define FABLE_RETAIL_CAISTATEGROUP_CREATURETAKECOVER_UPDATE
#define FABLE_RETAIL_MOVE_FROM_COVER_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PROJECTILESTRAFE
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/NCreatureMode.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"
#include "engine/CAIStateGroup_CreatureTakeCover.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JumpOutFromCover.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"

const float MIN_JUMP_OUT_DISTANCE = 0.8f;
const float MAX_JUMP_OUT_DISTANCE = 1.2f;

#ifndef FABLE_COVER_LINK_PRODUCTION
bool CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition(
    const C3DVector& hidden_cover_pos, const CIntelligentPointer<const CThing>& p_cover_thing)
{
    if (!IS_THING_ALIVE(PTargetThing))
        return false;

    C3DVector targ_pos = PTargetThing->GetTCGraphicAppearance()->GetFocalPos(1.0f);
    C3DVector line_from_target_to_first_pos = hidden_cover_pos - targ_pos;
    line_from_target_to_first_pos.Z = 0.0f;
    float rad = line_from_target_to_first_pos.GetAccurateMagnitude();
    line_from_target_to_first_pos /= rad;
    C3DVector perp = line_from_target_to_first_pos.CrossWithUp();
    C3DVector pref_dir = GetCreature().GetPos() - hidden_cover_pos;
    if (pref_dir.Dot(perp) < 0)
        perp *= -1.0f;

    float theta_1 = 0;
    float theta_2 = 0.25f;
    C3DVector shoot_from_pos = hidden_cover_pos;
    bool found_edge = false;
    bool found_clear_spot = false;
    C3DVector last_clear_shoot_pos = hidden_cover_pos;
    do {
        if (!found_edge) {
            C3DVector shootPos;
            float test_theta = (theta_1 + theta_2) * 0.5f;
            C3DVector test_pos = C3DVector(targ_pos.X,targ_pos.Y,0) +
                (line_from_target_to_first_pos * (float)GFCos(test_theta) + perp * (float)GFSin(test_theta)) * rad;
            if (!IS_THING_ALIVE(p_cover_thing))
                return false;
            CMeshIntersectionData dat;
            if (p_cover_thing->GetPhysicsTC()->GetPhysicsMeshObject().GetPointIntersectionFromTo(targ_pos,test_pos,dat)) {
                theta_1 = test_theta;
            } else {
                shoot_from_pos = test_pos;
                last_clear_shoot_pos = test_pos;
                theta_2 = test_theta;
                found_clear_spot = true;
            }
            if (theta_2 - theta_1 < 0.025f) {
                if (found_clear_spot) {
                    found_edge = true;
                    shoot_from_pos = last_clear_shoot_pos;
                } else {
                    return false;
                }
            }
        }
        AIAction_DoNothing();
    } while (!found_edge);
    TimingCritical = true;
    EAIActionReturn ret;
    bool nav;
    do {
        float dis_to_dest = (shoot_from_pos - GetCreature().GetPos()).GetMagnitude2D();
        if (HasJumpOutAnims && dis_to_dest > MIN_JUMP_OUT_DISTANCE && dis_to_dest < MAX_JUMP_OUT_DISTANCE) {
            C3DVector jump_direction = shoot_from_pos - GetCreature().GetPos();
            ret = AIAction_PerformActionAndWait(CCreatureAction_JumpOutFromCover(GetCreature(),*PTargetThing,jump_direction),false);
        } else {
            ret = AIAction_ProjectileAttackAndStrafeToPos(ACTION_REPEAT_CALLBACK, shoot_from_pos, PTargetThing, nav, AI_MOVEMENT_RUNNING, true);
        }
        if (!IS_THING_ALIVE(PTargetThing) || !IS_THING_ALIVE(p_cover_thing)) {
            TimingCritical = false;
            return false;
        }
    } while (ret == AI_ACTION_IN_PROGRESS);
    TimingCritical = false;
    if (ret == AI_ACTION_FINISHED)
        return true;
    return false;
}
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
namespace {
struct Storage {
    unsigned long words[128];
    void* at(int n=0){return reinterpret_cast<char*>(words)+n;}
    void put(int n,const void*p){memcpy(at(n),&p,4);}
    void byte(int n,int value){reinterpret_cast<unsigned char*>(words)[n]=(unsigned char)value;}
};
struct WorldCase {
    int targetState,coverState,mask,side,canJump,distance,repeat,result,drop,id;
    Storage state,brain,actor,target,cover,phys,graphic,coverHandle;
    bool returned; int checks,yields,positions,actionCount,jumps,strafes,sounds,ctors,destructs;
    C3DVector focal,hidden,aim,lastTest,expectedJump;
    double lo,hi;float actorX;bool clear;
} g;
void test(bool value,int line){if(!value){printf("case %d line %d\n",g.id,line);exit(1);}}
#define CHECK(v) test((v),__LINE__)
bool close(float a,float b){return fabs(a-b)<0.0001;}
bool same(const C3DVector& a,const C3DVector& b){return close(a.X,b.X)&&close(a.Y,b.Y)&&close(a.Z,b.Z);}
void die(Storage& s){s.byte(0x91,1);}
const float distances[]={0.5f,0.8f,1.0f,1.2f,1.5f};
int actionResult(){
    ++g.actionCount;
    if(g.drop==1)die(g.target);
    if(g.drop==2)die(g.cover);
    return g.actionCount<=g.repeat ? AI_ACTION_IN_PROGRESS : g.result;
}
}
const double TWO_PI=(double)6.2831855f;
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObject* item;memcpy(&item,reinterpret_cast<const char*>(this)+4,4);return item;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item){memcpy(reinterpret_cast<char*>(this)+4,&item,4);}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
CPhysicsMeshObject::~CPhysicsMeshObject(){++g.destructs;}
CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const { CHECK(this==g.phys.at());return CPhysicsMeshObject(); }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetFocalPos(float time) const {
    CHECK(this==g.graphic.at() && time==1);return g.focal;
}
const C3DVector& CThing::GetPos() const {
    static C3DVector where;
    CHECK(this==g.actor.at());++g.positions;
    if(g.positions==1)where=C3DVector(g.hidden.X,g.hidden.Y+(g.side?2.0f:-2.0f),5);
    else where=C3DVector(g.aim.X-distances[g.distance],g.aim.Y,g.aim.Z);
    g.actorX=where.X;return where;
}
bool CPhysicsMeshObject::GetPointIntersectionFromTo(const C3DVector& from,const C3DVector& to,CMeshIntersectionData&) const {
    CHECK(same(from,g.focal));double mid=(g.lo+g.hi)*0.5;
    C3DVector predicted((float)(g.focal.X+10.0*cos(mid*TWO_PI)),(float)(g.focal.Y+(g.side?10:-10)*sin(mid*TWO_PI)),0);
    CHECK(same(predicted,to));CHECK(g.checks<4);bool blocked=(g.mask&(1<<g.checks))!=0;
    if(blocked)g.lo=mid;else{g.hi=mid;g.clear=true;g.aim=to;}
    g.lastTest=to;++g.checks;return blocked;
}
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing(){CHECK(this==g.state.at());++g.yields;if(g.drop==3)die(g.cover);if(g.drop==4)die(g.target);return AI_ACTION_FINISHED;}
CCharString::CCharString(const char* text,long length){CHECK(strcmp(text,"SWORD_SWING")==0&&length==-1);++g.sounds;}
CCharString::~CCharString(){}
CSoundPair CCombatActionBase::GetSoundPair(const CThingCreatureBase& c,const CCharString&){
    CHECK(&c==g.actor.at());CSoundPair sound; sound.FirstSound=32;sound.LastSound=47;return sound;
}
CCombatActionBase::CCombatActionBase(CThingCreatureBase& c,CThing& target,long priority,const CSoundPair& s){
    CHECK(&c==g.actor.at()&&&target==g.target.at()&&priority==150&&s.FirstSound==32&&s.LastSound==47);++g.ctors;
}
CCombatActionBase::~CCombatActionBase(){}
CCreatureActionBase* CCreatureAction_JumpOutFromCover::Clone()const{abort();return 0;}
void CCreatureAction_JumpOutFromCover::Initialise(){abort();}
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase& a,bool wait){
    CHECK(!wait&&this==g.state.at()&&*static_cast<unsigned char*>(g.state.at(0x1e))==1);
    C3DVector dir;memcpy(&dir,reinterpret_cast<const char*>(&a)+0x114,12);
    CHECK(same(dir,C3DVector(distances[g.distance],0,0)));++g.jumps;return (EAIActionReturn)actionResult();
}
EAIActionReturn CAIStateGroupBase::AIAction_ProjectileAttackAndStrafeToPos(EAIActionRepeat repeat,C3DVector pos,CIntelligentPointer<const CThing> target,bool& nav,EMovementType movement,bool flag){
    CHECK(this==g.state.at()&&repeat==ACTION_REPEAT_CALLBACK&&movement==AI_MOVEMENT_RUNNING&&flag);
    CHECK(same(pos,g.aim)&&target.Get()==g.target.at()&&*static_cast<unsigned char*>(g.state.at(0x1e))==1);nav=true;++g.strafes;return (EAIActionReturn)actionResult();
}
void CAIStateGroup_CreatureTakeCover::Update(){g.returned=MoveFromCoverToFiringPosition(g.hidden,*static_cast<CIntelligentPointer<const CThing>*>(g.coverHandle.at()));}
int main(){
    int cases=0;
    for(int target=0;target<3;++target)for(int cover=0;cover<3;++cover)for(int mask=0;mask<16;++mask)
    for(int side=0;side<2;++side)for(int jump=0;jump<2;++jump)for(int di=0;di<5;++di)
    for(int repeats=0;repeats<2;++repeats)for(int result=1;result<=3;++result)for(int drop=0;drop<5;++drop) {
        g.targetState=target;g.coverState=cover;g.mask=mask;g.side=side;g.canJump=jump;g.distance=di;g.repeat=repeats;g.result=result;g.drop=drop;g.id=++cases;
        memset(&g.state,0,sizeof(g.state));memset(&g.target,0,sizeof(g.target));memset(&g.cover,0,sizeof(g.cover));
        g.state.put(4,g.brain.at());g.brain.put(0x18,g.actor.at());g.state.byte(0x1d,jump);
        g.state.put(0x18,target?g.target.at():0);g.coverHandle.put(4,cover?g.cover.at():0);
        g.target.put(0x64,g.graphic.at());g.cover.put(0x60,g.phys.at());if(target==2)die(g.target);if(cover==2)die(g.cover);
        g.focal=C3DVector(0,0,1);g.hidden=C3DVector(10,0,0);g.aim=g.hidden;
        g.lo=0;g.hi=0.25;g.clear=false;g.checks=g.yields=g.positions=g.actionCount=g.jumps=g.strafes=g.sounds=g.ctors=g.destructs=0;
        static_cast<CAIStateGroup_CreatureTakeCover*>(g.state.at())->CAIStateGroup_CreatureTakeCover::Update();bool res=g.returned;
        bool trace=target==1&&cover==1,found=trace&&mask!=15&&drop!=3;int calls=found?(drop?1:repeats+1):0;
        CHECK(res==(found&&!drop&&result==AI_ACTION_FINISHED));CHECK(g.checks==(trace?(drop==3?1:4):0)&&g.yields==(trace?(drop==3?1:(mask==15?3:4)):0));
        CHECK(g.actionCount==calls);CHECK(*static_cast<unsigned char*>(g.state.at(0x1e))==0);
        CHECK(g.destructs>=g.checks);CHECK(g.ctors==g.jumps&&g.sounds==g.jumps);
        if(found){
            float actual=g.aim.X-g.actorX;bool expectJump=jump&&actual>0.8f&&actual<1.2f;
            CHECK(g.jumps==(expectJump?calls:0)&&g.strafes==(expectJump?0:calls));
        }
    }
    puts("0097a1b0_TEST PASS");return 0;
}

// These unused engine boundary calls fail the fixture if reached.
CCreatureActionBase::~CCreatureActionBase() {}
void CCombatActionBase::PerformAction() { abort(); }
CCreatureActionBase* CCombatActionBase::Clone() const { abort(); return 0; }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CCreatureActionBase::FinishAction() { abort(); }
bool CCreatureActionBase::IsPlayingAnimation() const { abort(); return 0; }
long CCreatureActionBase::GetAnimDelayTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationIndex() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); return 0; }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); return 0; }
void CCreatureActionBase::Initialise() { abort(); }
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
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); return CCharString(""); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); return 0; }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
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
void CCreatureActionBase::SetHitter(const CThing &) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); return 0; }
float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); return 0; }
bool CCreatureActionBase::IsToCauseRecoil() const { abort(); return 0; }
bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); return 0; }
bool CCreatureActionBase::IsPlayHitResponse() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); return 0; }
void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); return 0; }
bool CCreatureActionBase::PreventSneaking() const { abort(); return 0; }
void CCreatureActionBase::FrameUpdate() { abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); return 0; }
void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
void CCreatureActionBase::InitialiseActionMovement() { abort(); }
float CCreatureActionBase::GetFrameUpdateTime() const { abort(); return 0; }
float CCreatureActionBase::GetActionSpeedParameter() const { abort(); return 0; }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); return false; }
bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); return false; }
bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); return false; }
void CCreatureActionBase::OnAnimationLoaded() { abort(); }
bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); return false; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { abort(); }


void CCombatActionBase::FrameUpdate() { abort();  }
void CCombatActionBase::UpdateActionRunningTime() { abort();  }
float CCombatActionBase::GetFrameUpdateTime() const { abort(); return 0; }
void CCombatActionBase::Initialise() { abort();  }
long CCombatActionBase::GetAnimationIndex() const { abort(); return 0; }
float CCombatActionBase::GetTotalTimeSeconds() const { abort(); return 0; }
long CCombatActionBase::GetAnimationTransitionInTime() const { abort(); return 0; }
long CCombatActionBase::GetAnimDelayTime() const { abort(); return 0; }
bool CCombatActionBase::AllowsCombinationAnims() const { abort(); return 0; }
bool CCombatActionBase::IsActionReadyForInterruption() const { abort(); return 0; }
bool CCombatActionBase::IsActionReadyForInterruptionByMovement(const C3DVector & p0) const { abort(); return 0; }
unsigned long CCombatActionBase::GetAnimExtraFlags() const { abort(); return 0; }
void CCombatActionBase::OnBlowBlocked(bool p0) { abort();  }
C3DVector CCombatActionBase::GetNextPos() const { abort(); return C3DVector(0,0,0); }
bool CCombatActionBase::IsStrikeAction() const { abort(); return 0; }
bool CCombatActionBase::IsStrikeEvent(long p0) const { abort(); return 0; }
bool CCombatActionBase::IsStrikeEventActive() const { abort(); return 0; }
bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { abort(); return 0; }
bool CCombatActionBase::IsToUseRotationInAnimation() const { abort(); return 0; }
bool CCombatActionBase::IsToAlignWithGroundNormal() const { abort(); return 0; }
bool CCombatActionBase::IsToFaceTarget() const { abort(); return 0; }
bool CCombatActionBase::IsToFaceTargetAtStart() const { abort(); return 0; }
C3DVector CCombatActionBase::GetActionMovementVector() const { abort(); return C3DVector(0,0,0); }
bool CCombatActionBase::IsToPerformActionOnStrike() const { abort(); return 0; }
bool CCombatActionBase::IsToHitProneThings() const { abort(); return 0; }
float CCombatActionBase::GetIsToFaceTargetCone() const { abort(); return 0; }
float CCombatActionBase::GetIsToFaceTargetMinDist() const { abort(); return 0; }
CCharString CCombatActionBase::GetStrikeEventHelperName() const { abort(); return CCharString(""); }
float CCombatActionBase::GetDamageMultiplier() const { abort(); return 0; }
void CCombatActionBase::UpdateActionMoveToPos() { abort();  }
bool CCombatActionBase::IsVitalStrike() const { abort(); return 0; }
bool CCombatActionBase::IsKnockdownStrike() const { abort(); return 0; }
bool CCombatActionBase::IsBlockCounter() const { abort(); return 0; }
bool CCombatActionBase::IsMeleeFlourish() const { abort(); return 0; }
bool CCombatActionBase::IsDecapitatingAttack() const { abort(); return 0; }
bool CCombatActionBase::IsBlockable() const { abort(); return 0; }
bool CCombatActionBase::IsUsingAnimationMovement() const { abort(); return 0; }
bool CCombatActionBase::IsMovementUsingPhysics() const { abort(); return 0; }
void CCombatActionBase::InitialiseActionMovement() { abort();  }
void CCombatActionBase::FinishAction() { abort();  }
CTCWeaponTrail * CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long & p0) const { abort(); return 0; }
bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { abort(); return 0; }
void CCombatActionBase::OnAnimationLoaded() { abort();  }
