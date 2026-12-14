class CTCBase;
#define FABLE_RETAIL_GOTOPUB_DRINK_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ORIGINAL_SETPTR_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCTAVERNTABLE_SEAT
#define FABLE_RETAIL_CTCTAVERNTABLE_LIFETIMES_PASS23
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_WALKTOSEATANDSIT
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_UPDATE_PASS24
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERFORMACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISFREETOPERFORMACTION
#define FABLE_RETAIL_CTCTAVERNTABLE_FREESEAT
#define FABLE_RETAIL_CTCTAVERNTABLE_SEATS
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCAISCRATCHPAD_TABLESEAT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDREMOVEMODE
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCTavernTable.h"
#include "engine/CTCTavernTankard.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/campfire_types.h"
#include "engine/CRightHandedSet.h"
#include "engine/GFDebugPDynamicCast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

template<class T> union Image {
    double alignment;
    unsigned char data[sizeof(T)];
    T* clear(){memset(data,0,sizeof(data));return reinterpret_cast<T*>(data);}
    template<class U> U& field(unsigned offset){return *reinterpret_cast<U*>(data+offset);}
};
struct Pub : CAIStateGroup_GoToPub {
    void run() { CAIStateGroup_GoToPub::Update(); }
};
static Image<Pub> state;
static Image<CThingBuilding> building;
static Image<CThingObject> furniture[3],cup;
static Image<CAIBrain> brain;
static Image<CThingAICreature> resident;
static Image<CTCThingOwner> owner;
static Image<CTCTavernTable> seats[3];
static Image<CTCTavernGame> game;
static Image<CTCCreatureModeManager> modes;
static Image<CTCTavernTankard> contents;
static Image<CTCAIScratchpad> control;
static CThingObject* tankard;
static CThingAICreature* guest;
static CTCTavernTable* chair[3];
static unsigned long seed;
static bool walk,stop,canStand,continueAction,withGame,willSit,drinkOK,expired,playing,removeTable;
static int sample, checks, errors, requests, visits, terminateCalls, walkCalls, idle, choices;
static int active, endSeat, endGame, startGame, drinks, paying, wandering, gotUp, outputs, frees, releases;
static int seatAt, attempts, tries, cycleLimit,frame;
static void verify(bool b,int line) {
    ++checks;
    if (!b && ++errors<=6)printf("scenario %d at line %d\n",sample,line);
}
#define CHECK(x) verify((x),__LINE__)

inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {return reinterpret_cast<CBaseObject*>(PData);}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){PData=reinterpret_cast<CBaseObjectPointer*>(p);}
inline CCharString::CCharString(const char* text,long):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))){}
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){}
inline CCharString::~CCharString(){}
inline bool CCharString::operator!=(const char* t) const {CHECK(!*t);return PStringData!=0;}
long CMainGameComponent::ConstantFPS=30;
inline long __fastcall CWorld::GetFrame(){return frame;}
#ifdef FABLE_TEST_PUB_OWNERS
long __fastcall GFROR13(unsigned long);
#else
inline long __fastcall GFROR13(unsigned long x){return (x>>13)|(x<<19);}
#endif
inline unsigned long* CAIStateGroupBase::GetPWorldSeed() const {return &seed;}
inline void CAIStateGroupBase::Terminate(){++terminateCalls;}
inline bool CAIStateGroupBase::IsStopping() const {return stop;}
inline EAIActionReturn CAIStateGroupBase::AIAction_DoNothing()
{
    ++idle; CHECK(playing && state.data[0xa0]); return continueAction?AI_ACTION_IN_PROGRESS:AI_ACTION_FINISHED;
}
inline EAIActionReturn CAIStateGroupBase::AIAction_MinionWander(EMovementType motion,CThingBuilding* b)
{
    CHECK(paying==1 && motion==AI_MOVEMENT_WALKING && b==0); ++wandering;return AI_ACTION_FINISHED;
}
inline bool CAIStateGroup_GoToPub::WalktoSeatAndSit(bool inTime) {
    CHECK(inTime && SeatIndex==7 && ActionPointIndex==11);
    ++walkCalls; Sitting=willSit;return walk;
}
inline bool CAIStateGroup_GoToPub::ChooseAction(bool inTime)
{
    CHECK(inTime && !playing && !HandsOffMode);++choices;return continueAction;
}
inline bool CAIStateGroup_GoToPub::IsStaffed() {
    ++visits;CHECK(visits<=3);
    if(expired)frame=FrameLeavePub;
    if(removeTable)furniture[active].data[0x91]=1;
    if(withGame) {playing=!playing;game.data[0x20]=playing;}
    return visits<cycleLimit;
}
inline bool CAIStateGroup_GoToPub::Drink(){
    ++drinks; CHECK(drinks<=2); contents.field<float>(12)-=1;return drinkOK;
}
inline bool CAIStateGroup_GoToPub::PayAtBar(){++paying;CHECK(NextFramePub==frame+1800);return true;}
inline void CAIStateGroup_GoToPub::FreeSeat(){++frees; CHECK(!Sitting);}
inline bool CTCTavernTable::GetSeat(CThing& c,C3DVector&,CRightHandedSet&,long& point,long& seat,const CCharString* label)
{
    CHECK(&c==guest && !label);
    active=this==chair[0]?0:this==chair[1]?1:2;
    CHECK(this==chair[active] && !(tries&(1<<active)));tries|=1<<active;
    point=11;seat=7;return ++attempts==seatAt;
}
inline CThingObject* CTCTavernTable::GetTankard(long seat){CHECK(seat==7);return tankard;}
inline void CTCTavernTable::SetSeatState(long seat,bool used){CHECK(seat==7 && !used && !removeTable);++releases;}
inline bool CTCCreatureModeManager::AddMode(unsigned long m){CHECK(m==45); ++startGame;return true;}
inline void CTCCreatureModeManager::RemoveMode(unsigned long m){CHECK(m==45||m==11);if(m==11)++endSeat;else ++endGame;}

inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate()const {abort();}
inline CNavigationInput::CNavigationInput(){}
inline CBrainOutput::CBrainOutput(){}
inline CCreatureActionBase::~CCreatureActionBase(){}
inline CCombatActionBase::~CCombatActionBase(){}
inline CCreatureAction_GetUpFromSitting::CCreatureAction_GetUpFromSitting(CThingCreatureBase& c,const CCharString& anim,
    long mode,bool remove):SittingMode(mode),RemoveOnPerformAction(remove)
{
    CHECK(&c==guest && !mode && !remove);
    CHECK(!strcmp(*reinterpret_cast<const char* const*>(&anim),"SIT_AT_TABLE_OUTOF"));++gotUp;
}
inline bool CThingCreatureBase::IsFreeToPerformAction(const CCreatureActionBase&) const {CHECK(this==guest);return canStand;}
#ifndef FABLE_TEST_PUB_OWNERS
inline void CBrainOutput::SetAsPerformAction(const CCreatureActionBase&){CHECK(canStand);++requests;}
#endif
inline void CAIBrain::SetOutput(const CBrainOutput&){CHECK(requests==1);++outputs;}
// Unexpected action callbacks are fatal in this fixture.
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
inline void CCombatActionBase::PerformAction() { abort(); }
inline CCreatureActionBase* CCombatActionBase::Clone() const { abort(); }
inline void CCreatureAction_GetUpFromSitting::PerformAction() { abort(); }
inline CCreatureActionBase* CCreatureAction_GetUpFromSitting::Clone() const {
#ifdef FABLE_TEST_PUB_OWNERS
    CHECK(canStand);
    ++requests;
    return 0;
#else
    abort();
#endif
}

struct ObjectNode {
    ObjectNode* next;
    ObjectNode* previous;
    void* pointerVtable;
    CThingObject* item;
};
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static void bind(unsigned char* data,Component* entries,int count) {
    Component** span=reinterpret_cast<Component**>(data+0x44);
    span[0]=entries;span[1]=span[2]=entries+count;
    for(int i=0;i<count;++i) {
        unsigned k=entries[i].first;
        data[0x20+k/8]|=1<<(k%8);
    }
}
static void exercise(unsigned long bits,int stage) {
    ++sample;
    Pub* p=state.clear();
    state.field<CAIBrain*>(4)=brain.clear();
    guest=resident.clear();brain.field<CThingAICreature*>(0x18)=guest;
    CThingBuilding* place=building.clear();
    state.field<CThingBuilding*>(0x18)=stage==0?0:place;
    if(stage==1)building.data[0x91]=1;
    Component buildingLinks[1],tableLinks[3][2],guestLinks[2],cupLinks[1];
    buildingLinks[0]=Component(TCI_THING_OWNER,owner.clear());
    if(stage!=2)bind(building.data,buildingLinks,1);
    guestLinks[0]=Component(TCI_ENTITY_MODE_MANAGER,modes.clear());
    guestLinks[1]=Component(TCI_AI_SCRATCHPAD,control.clear());
    bind(resident.data,guestLinks,2);
    bool seatName=(bits&1)!=0, tableName=(bits&2)!=0;
    if(seatName)control.field<const char*>(0x74)="seat";
    if(tableName)control.field<const char*>(0x70)="table";
    withGame=(bits&4)!=0;playing=withGame && (bits&8)!=0;
    bool firstGame=playing;
    CTCTavernGame* activity=game.clear();game.data[0x20]=playing;
    ObjectNode nodes[5]={0};
    owner.field<ObjectNode*>(12)=nodes;
    int tables=stage==3?0:3;
    for(int j=0;j<=tables;++j) {
        nodes[j].next=nodes+(j+1)%(tables+1);
        nodes[j].previous=nodes+(j+tables)%(tables+1);
        if(j==0)continue;
        int i=j-1;
        nodes[j].item=furniture[i].clear();
        tableLinks[i][0]=Component(TCI_TAVERN_TABLE,chair[i]=seats[i].clear());
        tableLinks[i][1]=Component(TCI_TAVERN_GAME,activity);
        bind(furniture[i].data,tableLinks[i],withGame?2:1);
        if(stage==4) {
            if(i==0)nodes[j].item=0;
            if(i==1)furniture[i].data[0x91]=1;
            if(i==2)furniture[i].data[0x37]=0;
        }
    }
    tankard=(bits&16)?cup.clear():0;
    cupLinks[0]=Component(TCI_TAVERN_TANKARD,contents.clear());
    bind(cup.data,cupLinks,1);
    bool empty=(bits&32)!=0,dead=(bits&64)!=0;
    contents.field<float>(12)=empty?0:2.0f;
    if(dead)cup.data[0x91]=1;
    bool initialHands=(bits&128)!=0;
    state.data[0xa0]=initialHands;
    stop=(bits&256)!=0;canStand=(bits&512)!=0;
    continueAction=(bits&1024)!=0;willSit=(bits&2048)!=0;
    drinkOK=(bits&4096)!=0;expired=(bits&8192)!=0;
    removeTable=(bits&16384)!=0;
    cycleLimit=1+(bits>>15)%3;
    seatAt=stage==5?4:1+((bits>>18)%3);
    walk=stage!=6;
    seed=bits; frame=421;
    visits=terminateCalls=walkCalls=idle=choices=attempts=tries=0;
    endSeat=endGame=startGame=drinks=paying=wandering=gotUp=outputs=frees=releases=requests=0;
    p->run();
    CHECK(terminateCalls==1 && walkCalls==int(stage>=6));
    CHECK(attempts==(stage<5?0:stage==5?3:seatAt));
    if(stage<7) {CHECK(!paying && !visits && !gotUp);return;}
    bool scripted=seatName&&tableName;
    int turns=continueAction && (!expired || scripted)?cycleLimit:1;
    int games=0,raises=0,lowers=0;
    bool hands=initialHands;
    for(int k=0;k<turns;++k) {
        bool next=withGame && (firstGame!=(k%2!=0));
        if(hands!=next) {if(next)++raises;else ++lowers;}
        hands=next;
        games+=next;
    }
    CHECK(visits==turns && choices==turns-games && idle==games);
    CHECK(startGame==raises && endGame==lowers);
    CHECK((state.data[0xa1]!=0)==scripted && (state.data[0xa0]!=0)==hands);
    CHECK(state.field<long>(0x6c)==421+30*(100+long(seed%100)));
    bool finishDrink=!stop&&!hands&&tankard&&!empty&&!dead;
    bool leave=!finishDrink||drinkOK;
    bool stand=leave&&willSit;
    CHECK(drinks==(finishDrink?drinkOK?2:1:0));
    CHECK(gotUp==int(stand) && releases==int(stand&&!removeTable));
    CHECK(frees==int(stand) && endSeat==int(stand) && outputs==int(stand&&canStand));
    CHECK(paying==int(leave) && wandering==int(leave));
}
// Bind the nonvirtual fixture boundaries under their declared access and
// calling conventions. Virtual methods are exercised through the test action.
template<class F> static void requireBoundary(F f) { CHECK(f != 0); }
struct PubFixture : Pub {
    static void checkBindings() {
        requireBoundary(&PubFixture::WalktoSeatAndSit);
        requireBoundary(&PubFixture::ChooseAction);
        requireBoundary(&PubFixture::Drink);
        requireBoundary(&PubFixture::IsStaffed);
        requireBoundary(&PubFixture::FreeSeat);
        requireBoundary(&PubFixture::PayAtBar);
        requireBoundary(&PubFixture::GetPWorldSeed);
        requireBoundary(&PubFixture::Terminate);
        requireBoundary(&PubFixture::IsStopping);
        requireBoundary(&PubFixture::AIAction_DoNothing);
        requireBoundary(&PubFixture::AIAction_MinionWander);
        requireBoundary(&CTCTavernTable::SetSeatState);
        requireBoundary(&CTCTavernTable::GetSeat);
        requireBoundary(&CTCTavernTable::GetTankard);
        requireBoundary(&CThingCreatureBase::IsFreeToPerformAction);
        requireBoundary(&CBrainOutput::SetAsPerformAction);
        requireBoundary(&CAIBrain::SetOutput);
        requireBoundary(&CTCCreatureModeManager::AddMode);
        requireBoundary(&CTCCreatureModeManager::RemoveMode);
        requireBoundary(&CBaseIntelligentPointer::GetPItem);
        requireBoundary(&CBaseIntelligentPointer::SetPItem);
        requireBoundary(&CWorld::GetFrame);
        CHECK(GFROR13(8192)==1);
        guest=resident.clear();
        CCharString text("SIT_AT_TABLE_OUTOF");
        CCharString copy(text);
        CHECK(copy != "");
        CCreatureAction_GetUpFromSitting action(*guest,copy,0,false);
        CHECK(gotUp==1);
    }
};

int main()
{
    PubFixture::checkBindings();
    CBrainOutput unused;
    unsigned long x=621;
    for(int i=0;i<16384;++i) {
        x=x*1664525UL+1013904223UL;
        exercise(x,i<112?i%7:7);
    }
    printf("%d pub visits, %d checks, %d failures\n",sample,checks,errors);
    if(!errors)puts("0094ab00_TEST PASS");
    return errors!=0;
}
