// The selected navigation routine lives in the separate production object.
#define FABLE_RETAIL_KID_EVADE_LIFETIMES_PASS23
#define FABLE_RETAIL_CREATURE_NAV_NEXT_POS_PASS30
#define FABLE_RETAIL_AI_CREATURE_UPDATE_PASS29
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_FRAMEUPDATE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NCREATUREMODE_ISABLETOMOVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ

#include "fable_string.h"
#include "engine/EMovementType.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CNavigatorBase.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/NCreatureMode.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFRandom.h"
#include "fable_assert.h"


#include "engine/ETCInterfaceType.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase &) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &) { abort(); }
void CTCBase::Copy(const CTCBase &) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString &) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase &) { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent), ToBeRemoved(false), IsInGlobalUpdateTCs(false) {}
CTCBase::~CTCBase() {}

CTCCreatureNavigation::CTCCreatureNavigation(CThing& parent) : CTCBase(parent) {}
CTCCreatureNavigation::~CTCCreatureNavigation() {}
void CTCCreatureNavigation::FrameUpdate() { abort(); }
CNavigationInput::CNavigationInput() : Destination(9,8,7), Proximity(0), MovementType(AI_MOVEMENT_NULL), Speed(3) {}
const float DELTA_NOTIONAL_ZERO=0.0001f;

namespace {
void require(bool condition,int line) {
    if (!condition) { printf("navigation assertion at line %d\n",line); exit(1); }
}
#define CHECK(condition) require((condition),__LINE__)

class NavigationFixture : public CTCCreatureNavigation {
public:
    explicit NavigationFixture(CThing& parent) : CTCCreatureNavigation(parent) {}
    virtual ETCInterfaceType GetInterfaceType() const { return TCI_NAVIGATION; }
    virtual CCharString GetClassTypeName() const { abort(); }
};

template<class T> union AbiStorage {
    double alignment;
    unsigned char data[sizeof(T)];
    T& object() { return *reinterpret_cast<T*>(data); }
};
AbiStorage<CThingCreatureBase> actor;
AbiStorage<CWorld> world;
AbiStorage<CThingManager> manager;
AbiStorage<CNavigatorBase> navigator;
void* speed_slots[87];
void* world_slots[9];
void* route_slots[6];
C3DVector actor_pos(5,7,3), navigation_pos(20,30,40), step(4,6,8);
const CNavigationInput* request;
ENavigatorReturn reply;
int route_kind, options, speed_calls, route_calls, frame_reads, random_calls;
int movement, expected_speed_method;
float expected_speed;
bool able, has_goal, calculating, changed, setup_phase;
unsigned long seed;

bool same(const C3DVector& a,const C3DVector& b) { return a.X==b.X && a.Y==b.Y && a.Z==b.Z; }
bool bit(int n) { return ((options>>n)&1)!=0; }

struct CreatureCalls {
    float observe(int method,const C3DVector& destination,float speed) const {
        CHECK(this==static_cast<const void*>(actor.data) && &destination==&request->Destination);
        CHECK(method==expected_speed_method);
        ++speed_calls;
        return speed;
    }
    float walking(const C3DVector& v) const { return observe(0,v,4); }
    float running(const C3DVector& v) const { return observe(1,v,10); }
    float flying(const C3DVector& v) const { return observe(2,v,12); }
    float hoverSlow(const C3DVector& v) const { return observe(3,v,6); }
    float hoverMedium(const C3DVector& v) const { return observe(4,v,8); }
    float hoverFast(const C3DVector& v) const { return observe(5,v,11); }
};
struct WorldCalls {
    C3DVector centre() const { CHECK(this==static_cast<const void*>(world.data)); return C3DVector(2,3,3); }
};
struct NavigatorCalls {
    ENavigatorReturn record(int method,const C3DVector& from,const C3DVector& to,float proximity,float speed,
                            C3DVector& out,bool avoid,bool solid,bool reduce,bool fail,bool high,bool ignore,float distance) {
        CHECK(this==static_cast<const void*>(navigator.data) && ++route_calls==1 && method==route_kind);
        CHECK(&from==&navigation_pos && &to==&request->Destination);
        CHECK(distance==5 && speed==expected_speed);
        CHECK(proximity==(method==0?0:request->Proximity));
        CHECK(avoid==bit(0) && solid==!bit(1) && reduce==bit(2) && fail==bit(3) && high==bit(4) && ignore==bit(5));
        out=step;
        return reply;
    }
    ENavigatorReturn direct(const C3DVector& from,const C3DVector& to,float speed,C3DVector& out,bool avoid,bool solid,
                            bool reduce,bool fail,bool high,bool ignore,float distance) {
        return record(0,from,to,0,speed,out,avoid,solid,reduce,fail,high,ignore,distance);
    }
    ENavigatorReturn proximity(const C3DVector& from,const C3DVector& to,float near,float speed,C3DVector& out,bool avoid,
                               bool solid,bool reduce,bool fail,bool high,bool ignore,float distance) {
        return record(1,from,to,near,speed,out,avoid,solid,reduce,fail,high,ignore,distance);
    }
    ENavigatorReturn sight(const C3DVector& from,const C3DVector& to,float near,float speed,C3DVector& out,bool avoid,
                           bool solid,bool reduce,bool fail,bool high,bool ignore,float distance) {
        return record(2,from,to,near,speed,out,avoid,solid,reduce,fail,high,ignore,distance);
    }
};
template<class Method> void install(void** table,unsigned slot,Method method) {
    CHECK(sizeof(method)==sizeof(void*));
    memcpy(table+slot,&method,sizeof(void*));
}
void bind() {
    install(speed_slots,79,&CreatureCalls::walking);
    install(speed_slots,81,&CreatureCalls::running);
    install(speed_slots,83,&CreatureCalls::flying);
    install(speed_slots,84,&CreatureCalls::hoverSlow);
    install(speed_slots,85,&CreatureCalls::hoverMedium);
    install(speed_slots,86,&CreatureCalls::hoverFast);
    install(world_slots,8,&WorldCalls::centre);
    install(route_slots,3,&NavigatorCalls::direct);
    install(route_slots,4,&NavigatorCalls::proximity);
    install(route_slots,5,&NavigatorCalls::sight);
    void* table=speed_slots;
    memcpy(actor.data,&table,sizeof(table));
    table=world_slots; memcpy(world.data,&table,sizeof(table));
    table=route_slots; memcpy(navigator.data,&table,sizeof(table));
}
}

CWorld& CTCBase::GetWorld() const { return world.object(); }
const CWorld& CTCBase::PeekWorld() const { return world.object(); }
CThingManager& CTCBase::GetThingManager() { return manager.object(); }
unsigned long* CTCBase::GetPWorldSeed() const { return &seed; }
long __fastcall CWorld::GetFrame() { ++frame_reads; return 126; }
const C3DVector& CThing::GetPos() const { CHECK(this==static_cast<const void*>(actor.data)); return actor_pos; }
const C3DVector& CThingPhysical::PeekPos() const { CHECK(this==static_cast<const void*>(actor.data)); return navigation_pos; }
bool __fastcall NCreatureMode::IsAbleToMove(const CThing& thing) {
    CHECK(&thing==static_cast<const void*>(actor.data));
    return able;
}
float __fastcall GFFloatRandom(float limit,unsigned long* state) {
    CHECK(state==&seed && limit==4 && ++random_calls==1);
    return 1.5f;
}
long __fastcall GFROR13(unsigned long value) {
    CHECK(++random_calls==2 && value==(2*0x24a1+0x24df));
    return bit(0)?11:10;
}

// Public member harness sets and subsequently inspects the real receiver's private state.
void CTCCreatureNavigation::SetNavigationTarget(const CNavigationInput& input) {
    if(setup_phase) {
        PNavigator=&navigator.object();
        NavigationTarget=input;
        if(changed) NavigationTarget.Destination.X+=1;
        CalculatingNewRoute=calculating;
        GotNavigationTarget=has_goal;
        CanMoveThroughSolidObjects=bit(1);
        FrameLastNavigated=400;
        return;
    }
    const bool new_route=calculating || !has_goal || changed;
    CHECK(Speed==expected_speed);
    CHECK(GotNavigationTarget==(has_goal && !changed && reply!=NAV_REACHED_TARGET));
    CHECK(CalculatingNewRoute==(new_route && !step.IsNonZero()));
    const bool read_frame=!new_route && reply==NAV_MOVING_TO_TARGET;
    CHECK(FrameLastNavigated==(read_frame?126:-1) && frame_reads==int(read_frame));
}

int main() {
    const int method[]={-1,0,0,0,-1,1,1,2,3,4,5};
    const float base_speed[]={3,2,2,4,0,10,10,12,6,8,11};
    bind();
    int cases=0;
    for(movement=0;movement<=10;++movement)
    for(route_kind=0;route_kind<3;++route_kind)
    for(options=0;options<64;++options)
    for(int state=0;state<8;++state)
    for(int result=0;result<3;++result) {
        NavigationFixture component(actor.object());
        CNavigationInput input;
        request=&input;
        input.MovementType=static_cast<EMovementType>(movement);
        input.Proximity=route_kind==0?(bit(0)?-0.25f:0):0.25f;
        able=bit(2);
        expected_speed_method=method[movement];
        expected_speed=able?base_speed[movement]:0;
        if (able && movement==AI_MOVEMENT_NON_CONSTANT_RUNNING) expected_speed+=bit(0)?1.5f:-1.5f;
        has_goal=(state&1)!=0; calculating=(state&2)!=0; changed=(state&4)!=0;
        step=C3DVector(bit(0)?0.00005f:4.0f,0,0);
        reply=static_cast<ENavigatorReturn>(result);
        manager.data[0x54]=bit(4);
        speed_calls=route_calls=frame_reads=random_calls=0;
        seed=2;
        setup_phase=true;
        component.SetNavigationTarget(input);
        CTCCreatureNavigation::CCreatureNavOutput out=component.GetNextNavPosOnRoute(
            input,route_kind==2,bit(0),bit(2),bit(3),bit(5));
        setup_phase=false;
        component.SetNavigationTarget(input);
        CHECK(out.NavResult==reply && same(out.MovementVector,step));
        CHECK(route_calls==1);
        const int speed_count=able && method[movement]>=0?(movement==AI_MOVEMENT_NON_CONSTANT_RUNNING?2:1):0;
        CHECK(speed_calls==speed_count && random_calls==(speed_count==2?2:0));
        ++cases;
    }
    CHECK(cases==50688);
    puts("006cbac0_TEST PASS");
    return 0;
}