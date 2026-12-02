#define FABLE_ORB_LINK_PRODUCTION
// Leaf: ?FrameUpdate@CModeSummonerLightningOrb@NCreatureMode@@UAEXXZ
// Flags:
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_MEMBER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CAMTOOLS_TYPED
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#include <math.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCreatureMode_CModeSummonerLightningOrb.h"
#include "engine/CCreatureAction_SummonerLightningOrbOutOf.h"
#include "engine/GFAngles.h"
#include "engine/GFCos.h"
#include "engine/GFSqr.h"
#include "engine/GFLimit.h"
#include "engine/ThingAlive.h"

#ifndef FABLE_ORB_LINK_PRODUCTION
void NCreatureMode::CModeSummonerLightningOrb::FrameUpdate()
{
    CTCCreatureModeManager::CModeBase::FrameUpdate();
    if (IS_THING_ALIVE(PTarget)) {
        C3DVector line = PTarget->GetPos() - GetParentThing().GetPos();
        line.Z = 0;
        line.AccurateNormalise();
        C3DVector facing = GetParentThing().GetPhysicsTC()->GetFacingVector();
        float cos_thet = line.Dot(facing);
        if (cos_thet < -1.0f) cos_thet = -1.0f;
        else if (cos_thet > 1.0f) cos_thet = 1.0f;
        float theta = GFArcCos(cos_thet);
        float max_rot_angle = 10.0f / 360.0f;
        float rot_increment = max_rot_angle;
        GFLimitUpper(rot_increment, (float)fabs(theta));
        C3DVector perp = facing.Cross(line);
        if (perp.Z > 0.0f)
            rot_increment *= -1.0f;
        facing.Rotate(C3DVector(0,0,1), rot_increment);
        GetParentThing().GetPhysicsTC()->SetRHSet(CRightHandedSet(C3DVector(0,0,1), facing));
    }
    if (--Timer == -1) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(GetParentThing());
        const float DIST_TO_SMASH_GROUND = 4.0f;
        const float DEGREES_CONE_FOR_SHOOT = 45.0f;
        bool ground_smash = false;
        if (!IS_THING_ALIVE(PTarget))
            ground_smash = true;
        else if ((PTarget->GetPos() - creature.GetPos()).GetSquaredMagnitude2D() < GFSqr(DIST_TO_SMASH_GROUND))
            ground_smash = true;
        else {
            C3DVector line_to_target = PTarget->GetPos() - creature.GetPos();
            line_to_target.Z = 0;
            if (line_to_target.IsNonZero())
                line_to_target.AccurateNormalise();
            float cos_thet = line_to_target.Dot(creature.GetPhysicsTC()->GetFacingVector());
            if (cos_thet < GFCos((float)(DEGREES_CONE_FOR_SHOOT / 360.0)))
                ground_smash = true;
        }
        if (!ground_smash) {
            if (IS_THING_ALIVE(PTarget) && PTarget->GetDefName() != "OBJECT_LPDD_FIREHEART_01") {
                const CGameCameraManager* pcam_man;
                if (GetWorld().GetGameCamera()->GetCameraManager(&pcam_man)) {
                    C3DVector int_pos;
                    C3DVector int_normal;
                    const CThing* phit_thing;
                    float cam_rad;
                    if (!pcam_man->GetCameraTools().IsLineOfSight(GetParentThing().GetPos() + C3DVector(0,0,2),
                            PTarget->GetPos() + C3DVector(0,0,2), int_pos, int_normal, cam_rad, &phit_thing,
                            static_cast<NCameraModes::CTools::ELOSTest>(NCameraModes::CTools::TEST_THINGS | NCameraModes::CTools::TEST_LANDSCAPE), false))
                        ground_smash = true;
                }
            }
        }
        if (ground_smash)
            creature.SetCurrentAction(CCreatureAction_SummonerLightningOrbOutOfGroundSmash(creature));
        else
            creature.SetCurrentAction(CCreatureAction_SummonerLightningOrbOutOf(creature, PTarget.Get()));
    }
}
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
struct Store {
    unsigned long data[128];
    void* at(unsigned n=0){return reinterpret_cast<char*>(data)+n;}
    void put(unsigned n,void* p){memcpy(at(n),&p,sizeof(p));}
};
struct Case {int target,timer,position,change,camera,visible;};
struct State {
    Case test;
    Store mode, parent, target, physics, world, camera, manager, physTable, camTable;
    C3DVector position, direction;
    int id, frames, targetReads, positions, normalised, facingRead, rotated, facingSet, lookups, cameras, queries;
    int action, installs, drops; float increment;
} g;
void check(bool b,int ln){if(!b){printf("case %d line %d\n",g.id,ln);exit(1);}}
#define CHECK(x) check((x),__LINE__)
template<class P> void* slot(P p){void* addr=0;CHECK(sizeof(p)==sizeof(addr));memcpy(&addr,&p,sizeof(addr));return addr;}
C3DVector scenePoint(int kind){
    switch(kind){case 0:return C3DVector(0,1,5);case 1:return C3DVector(0,4,1);
    case 2:return C3DVector(0,10,7);case 3:return C3DVector(0,-10,-1);case 4:return C3DVector(-10,0,9);
    case 5:return C3DVector(10,0,9);case 6:return C3DVector(1,10,1);default:return C3DVector(0,0,1);}
}
bool nearValue(float a,float b){return fabs(a-b)<0.0001;}
float expectedTurn(C3DVector p){
    double len=sqrt(p.X*p.X+p.Y*p.Y);double angle=acos(len>0?p.Y/len:0)/(2.0*3.141592653589793);
    if(angle>1.0/36.0)angle=1.0/36.0;
    return (float)(p.X<0?-angle:angle);
}
struct Dispatch {
    C3DVector facing() const {CHECK(this==g.physics.at());++g.facingRead;return g.direction;}
    void orient(const CRightHandedSet& r){
        CHECK(this==g.physics.at());++g.facingSet;
        CHECK(nearValue(r.GetUp().X,0)&&nearValue(r.GetUp().Y,0)&&nearValue(r.GetUp().Z,1));
        g.direction=r.GetForward();
    }
    bool manager(const CGameCameraManager** out)const{
        ++g.cameras;CHECK(this==g.camera.at());if(g.test.camera==0)return false;
        *out=static_cast<const CGameCameraManager*>(g.manager.at());return true;
    }
};
}
const float DELTA_NOTIONAL_ZERO=0.0001f;
unsigned long GFastOneOverSqrtTable[128]={0};
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CHECK(this==g.mode.at(0x74));++g.targetReads;
    CBaseObject* value;memcpy(&value,reinterpret_cast<const char*>(this)+4,4);return value;
}
void CTCCreatureModeManager::CModeBase::FrameUpdate(){CHECK(this==g.mode.at());++g.frames;}
CWorld& CTCCreatureModeManager::CModeBase::GetWorld()const{CHECK(this==g.mode.at());return *static_cast<CWorld*>(g.world.at());}
const C3DVector& CThing::GetPos() const {
    static C3DVector zero(0,0,0);
    if(this==g.parent.at())return zero;
    CHECK(this==g.target.at());++g.positions;
    if(g.test.change==1 && g.positions==3){static C3DVector flat(0,0,0);return flat;}
    if(g.positions==3 && g.test.change==2)g.mode.put(0x78,0);
    return g.position;
}
C3DVector& C3DVector::AccurateNormalise(){
    ++g.normalised;double n=sqrt(X*X+Y*Y+Z*Z);
    if(n>0){X=(float)(X/n);Y=(float)(Y/n);Z=(float)(Z/n);}return *this;
}
void C3DVector::Rotate(const C3DVector& axis,float turn){
    CHECK(nearValue(axis.X,0)&&nearValue(axis.Y,0)&&nearValue(axis.Z,1));CHECK(nearValue(turn,expectedTurn(g.position)));
    ++g.rotated;g.increment=turn;const double a=turn*6.283185307179586;
    const float oldX=X;X=(float)(oldX*cos(a)+Y*sin(a));Y=(float)(Y*cos(a)-oldX*sin(a));
}
CDefString CThing::GetDefName()const{CHECK(this==g.target.at());++g.lookups;return CDefString();}
bool CDefString::operator!=(const char* text)const{CHECK(!strcmp(text,"OBJECT_LPDD_FIREHEART_01"));return g.test.change!=3;}
bool NCameraModes::CTools::IsLineOfSight(const C3DVector& a,const C3DVector& b,C3DVector& point,C3DVector& normal,float& radius,const CThing** hit,ELOSTest flags,bool opt)const{
    CHECK(this==g.manager.at(0x78));CHECK(a.X==0&&a.Y==0&&a.Z==2);
    CHECK(b.X==g.position.X&&b.Y==g.position.Y&&b.Z==g.position.Z+2);
    CHECK(flags==3&&!opt);++g.queries;point=a;normal=b;radius=0;*hit=0;return g.test.visible!=0;
}
CCreatureAction_SummonerLightningOrbOutOfGroundSmash::CCreatureAction_SummonerLightningOrbOutOfGroundSmash(CThingCreatureBase& owner){CHECK(&owner==g.parent.at());CHECK(!g.action);g.action=1;}
CCreatureAction_SummonerLightningOrbOutOf::CCreatureAction_SummonerLightningOrbOutOf(CThingCreatureBase& owner,CThing* target){
    CHECK(&owner==g.parent.at());CHECK(target==(g.test.change==2?0:g.target.at()));CHECK(!g.action);g.action=2;
}
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&){CHECK(this==g.parent.at()&&g.action);++g.installs;return true;}
CCombatActionBase::~CCombatActionBase(){++g.drops;}

static void run(Case c,int id) {
    memset(&g,0,sizeof(g));g.test=c;g.id=id;g.position=scenePoint(c.position);g.direction=C3DVector(0,1,0);
    g.mode.put(4,g.parent.at());g.mode.put(0x78,c.target?g.target.at():0);g.mode.data[0x8c/4]=c.timer;
    *static_cast<unsigned char*>(g.target.at(0x91))=c.target==1;
    g.parent.put(0x60,g.physics.at());g.physics.put(0,g.physTable.at());g.physTable.put(70*4,slot(&Dispatch::facing));g.physTable.put(75*4,slot(&Dispatch::orient));
    g.world.put(0x34,g.camera.at());g.camera.put(0,g.camTable.at());g.camTable.put(40,slot(&Dispatch::manager));
    NCreatureMode::CModeSummonerLightningOrb* m=static_cast<NCreatureMode::CModeSummonerLightningOrb*>(g.mode.at());
    m->NCreatureMode::CModeSummonerLightningOrb::FrameUpdate();
    const bool live=c.target==2,tick=c.timer==0;
    const float x=g.position.X,y=g.position.Y;double dist=x*x+y*y;
    const bool aim=tick&&live&&dist>=16;
    bool clear=false,checkName=false,checkCamera=false,checkSight=false;
    if(aim&&c.change!=1){
        double turn=expectedTurn(g.position)*6.283185307179586;
        double dot=(x*sin(turn)+y*cos(turn))/sqrt(dist);
        clear=dot>=cos(3.141592653589793/4);
        checkName=clear&&c.change!=2;checkCamera=checkName&&c.change!=3;checkSight=checkCamera&&c.camera;
        if(checkSight&&!c.visible)clear=false;
    }
    CHECK(g.frames==1 && (long)g.mode.data[0x8c/4]==c.timer-1);
    CHECK(g.rotated==int(live) && g.facingSet==int(live) && g.facingRead==live+aim);
    CHECK(g.normalised==live+(aim&&c.change!=1));
    CHECK(g.lookups==int(checkName) && g.cameras==int(checkCamera) && g.queries==int(checkSight));
    CHECK(g.positions==live+(tick&&live)+aim+checkSight);
    CHECK(g.installs==int(tick) && g.drops==int(tick) && g.action==(tick?(clear?2:1):0));
}
int main(){
    int n=0;for(int a=0;a<3;++a)for(int t=0;t<3;++t)for(int p=0;p<8;++p)for(int d=0;d<4;++d)for(int c=0;c<2;++c)for(int v=0;v<2;++v){
        Case x={a,t-1,p,d,c,v};run(x,n++);
    }
    CHECK(n==1152);puts("008dfb00_TEST PASS");return 0;
}

// The original combat-action temporary has a vtable. These unused engine boundary calls fail the fixture if reached.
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

CCreatureActionBase* CCreatureAction_SummonerLightningOrbOutOf::Clone() const { abort();return 0; }
void CCreatureAction_SummonerLightningOrbOutOf::Initialise() { abort(); }
void CCreatureAction_SummonerLightningOrbOutOf::PerformAction() { abort(); }
void CCreatureAction_SummonerLightningOrbOutOf::FinishAction() { abort(); }

CCreatureActionBase* CCreatureAction_SummonerLightningOrbOutOfGroundSmash::Clone() const { abort();return 0; }
void CCreatureAction_SummonerLightningOrbOutOfGroundSmash::Initialise() { abort(); }
void CCreatureAction_SummonerLightningOrbOutOfGroundSmash::PerformAction() { abort(); }
void CCreatureAction_SummonerLightningOrbOutOfGroundSmash::FinishAction() { abort(); }