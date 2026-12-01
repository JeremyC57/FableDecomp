#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "engine/EMovementType.h"
#include "engine/ENavigatorReturn.h"

namespace RouteFixture {
const float DELTA_NOTIONAL_ZERO = 0.0001f;

struct FixtureVector {
    float X, Y, Z;
    FixtureVector(float x=0,float y=0,float z=0): X(x),Y(y),Z(z) {}
    FixtureVector operator-(const FixtureVector& other) const
    {
        return FixtureVector(X-other.X,Y-other.Y,Z-other.Z);
    }
    bool operator==(const FixtureVector& other) const
    {
        return fabs(X-other.X)<=DELTA_NOTIONAL_ZERO
            && fabs(Y-other.Y)<=DELTA_NOTIONAL_ZERO
            && fabs(Z-other.Z)<=DELTA_NOTIONAL_ZERO;
    }
    float GetMagnitude() const { return static_cast<float>(sqrt(X*X+Y*Y+Z*Z)); }
    bool IsNonZero() const { return Y*Y+X*X+Z*Z > DELTA_NOTIONAL_ZERO*DELTA_NOTIONAL_ZERO; }
};

struct FixtureInput {
    FixtureVector Destination;
    float Proximity;
    EMovementType MovementType;
    float Speed;
    FixtureInput(): Destination(9,8,7),Proximity(0),MovementType(AI_MOVEMENT_NULL),Speed(3) {}
    bool operator==(const FixtureInput& other) const
    {
        if (!(MovementType==other.MovementType
              && fabs(Proximity-other.Proximity)<DELTA_NOTIONAL_ZERO
              && Destination==other.Destination))
            return false;
        if (MovementType==AI_MOVEMENT_NULL && !(fabs(Speed-other.Speed)<DELTA_NOTIONAL_ZERO))
            return false;
        return true;
    }
    bool operator!=(const FixtureInput& other) const { return !(*this==other); }
};

struct FixtureCreature {
    enum Probe { Walk,Run,Fly,HoverSlow,HoverMedium,HoverFast };
    bool Able;
    FixtureVector Destination;
    FixtureVector Pos;
    FixtureVector Peek;
    Probe Calls[3];
    int CallCount;
    FixtureCreature(): Able(true),Destination(9,8,7),Pos(5,7,3),Peek(20,30,40),CallCount(0) {}
    float Observe(Probe probe,const FixtureVector& where,float speed)
    {
        assert(where==Destination);
        assert(CallCount<3);
        Calls[CallCount++]=probe;
        return speed;
    }
    float GetMaxWalkingSpeed(const FixtureVector& pos) { return Observe(Walk,pos,4); }
    float GetMaxRunningSpeed(const FixtureVector& pos) { return Observe(Run,pos,10); }
    float GetMaxFlyingSpeed(const FixtureVector& pos) { return Observe(Fly,pos,12); }
    float GetMaxHoverSpeedSlow(const FixtureVector& pos) { return Observe(HoverSlow,pos,6); }
    float GetMaxHoverSpeedMedium(const FixtureVector& pos) { return Observe(HoverMedium,pos,8); }
    float GetMaxHoverSpeedFast(const FixtureVector& pos) { return Observe(HoverFast,pos,11); }
    const FixtureVector& GetPos() const { return Pos; }
    const FixtureVector& PeekPos() const { return Peek; }
};

namespace NCreatureMode {
bool IsAbleToMove(const FixtureCreature& creature) { return creature.Able; }
}

struct FixtureWorld {
    static int FrameReads;
    FixtureVector GetGameLODCentre() const { return FixtureVector(2,3,3); }
    static long GetFrame() { ++FrameReads; return 126; }
};
int FixtureWorld::FrameReads = 0;

struct FixtureManager {
    bool Paused;
    FixtureManager(): Paused(false) {}
    bool IsNonScriptedEntitesPauseMode() const { return Paused; }
};

struct FixtureNavigator {
    enum Mode { None,Direct,Proximity,LineOfSight };
    Mode SeenMode;
    FixtureVector SeenFrom, SeenDestination, ResultVector;
    float SeenProximity, SeenSpeed, SeenDistance;
    bool SeenFlags[6];
    ENavigatorReturn Result;
    FixtureNavigator(): SeenMode(None),ResultVector(4,6,8),Result(NAV_MOVING_TO_TARGET) {}
    ENavigatorReturn Record(Mode mode,const FixtureVector& from,const FixtureVector& destination,float proximity,
        float speed,FixtureVector& out,bool avoid,bool solid,bool reduce,bool fail,bool priority,bool ignore,float distance)
    {
        assert(SeenMode==None);
        SeenMode=mode;
        SeenFrom=from;
        SeenDestination=destination;
        SeenProximity=proximity;
        SeenSpeed=speed;
        SeenDistance=distance;
        SeenFlags[0]=avoid;
        SeenFlags[1]=solid;
        SeenFlags[2]=reduce;
        SeenFlags[3]=fail;
        SeenFlags[4]=priority;
        SeenFlags[5]=ignore;
        out=ResultVector;
        return Result;
    }
    ENavigatorReturn MoveToPos(const FixtureVector& from,const FixtureVector& to,float speed,FixtureVector& out,
        bool avoid,bool solid,bool reduce,bool fail,bool priority,bool ignore,float distance)
    {
        return Record(Direct,from,to,0,speed,out,avoid,solid,reduce,fail,priority,ignore,distance);
    }
    ENavigatorReturn MoveToPosProximity(const FixtureVector& from,const FixtureVector& to,float proximity,float speed,
        FixtureVector& out,bool avoid,bool solid,bool reduce,bool fail,bool priority,bool ignore,float distance)
    {
        return Record(Proximity,from,to,proximity,speed,out,avoid,solid,reduce,fail,priority,ignore,distance);
    }
    ENavigatorReturn MoveToNavLineOfSightProximity(const FixtureVector& from,const FixtureVector& to,float proximity,
        float speed,FixtureVector& out,bool avoid,bool solid,bool reduce,bool fail,bool priority,bool ignore,float distance)
    {
        return Record(LineOfSight,from,to,proximity,speed,out,avoid,solid,reduce,fail,priority,ignore,distance);
    }
};

struct FixtureRandom {
    unsigned long Seed;
    bool AddWobble;
    float Limit;
    int Calls;
    FixtureRandom(): Seed(2),AddWobble(false),Limit(0),Calls(0) {}
};
static FixtureRandom* Random;
float GFFloatRandom(float limit,unsigned long* seed)
{
    assert(seed==&Random->Seed && *seed==2 && Random->Calls==0);
    Random->Limit=limit;
    ++Random->Calls;
    *seed=5;
    return 1.5f;
}
unsigned long GFRandom(unsigned long range,unsigned long* seed)
{
    assert(range==2 && seed==&Random->Seed && *seed==5 && Random->Calls==1);
    ++Random->Calls;
    *seed=11;
    return Random->AddWobble ? 1 : 0;
}

struct FixtureRoute {
    struct CCreatureNavOutput { ENavigatorReturn NavResult; FixtureVector MovementVector; };
    FixtureInput NavigationTarget;
    FixtureCreature Creature;
    FixtureNavigator Navigator;
    FixtureNavigator* PNavigator;
    FixtureWorld World;
    FixtureManager Manager;
    float Speed;
    long FrameLastNavigated;
    bool CalculatingNewRoute;
    bool CanMoveThroughSolidObjects;
    bool GotNavigationTarget;
    FixtureRoute(): PNavigator(&Navigator),Speed(-1),FrameLastNavigated(9),CalculatingNewRoute(false),
        CanMoveThroughSolidObjects(false),GotNavigationTarget(true) {}
    FixtureCreature& GetParentCreature() { return Creature; }
    FixtureCreature& GetParentThing() { return Creature; }
    bool HasGotNavigationTarget() const { return GotNavigationTarget; }
    void SetGotNavigationTarget(bool got) { GotNavigationTarget=got; }
    FixtureManager& GetThingManager() { return Manager; }
    const FixtureWorld& PeekWorld() const { return World; }
    FixtureWorld& GetWorld() { return World; }
    unsigned long* GetPWorldSeed() const { return &Random->Seed; }
    CCreatureNavOutput GetNextNavPosOnRoute(const FixtureInput&,bool,bool,bool,bool,bool);
};

#define FABLE_RETAIL_ASSERT(condition) ((void)0)

FixtureRoute::CCreatureNavOutput FixtureRoute::GetNextNavPosOnRoute(
    const FixtureInput& nav_input, bool force_los, bool avoid_dynamic_obstacles,
    bool reduce_speed_when_near, bool fail_on_dynamic_blockage, bool ignore_path_preferability)
{
    FixtureCreature& creature = GetParentCreature();
    CCreatureNavOutput output;
    float speed = 0.0f;

    if (HasGotNavigationTarget() && NavigationTarget != nav_input) {
        SetGotNavigationTarget(false);
        CalculatingNewRoute = true;
    } else if (!HasGotNavigationTarget()) {
        CalculatingNewRoute = true;
    }

    if (NCreatureMode::IsAbleToMove(GetParentThing())) {
        switch (nav_input.MovementType) {
        case AI_MOVEMENT_SNEAKING:
            speed = creature.GetMaxWalkingSpeed(nav_input.Destination) * 0.5f;
            break;
        case AI_MOVEMENT_SLOW_WALKING:
            speed = creature.GetMaxWalkingSpeed(nav_input.Destination) * 0.5f;
            break;
        case AI_MOVEMENT_WALKING:
            speed = creature.GetMaxWalkingSpeed(nav_input.Destination);
            break;
        case AI_MOVEMENT_RUNNING:
            speed = creature.GetMaxRunningSpeed(nav_input.Destination);
            break;
        case AI_MOVEMENT_NON_CONSTANT_RUNNING: {
            float rand_wobble = GFFloatRandom(creature.GetMaxRunningSpeed(nav_input.Destination) * 0.4f, GetPWorldSeed());
            if (!GFRandom(2, GetPWorldSeed()))
                rand_wobble = -rand_wobble;
            speed = creature.GetMaxRunningSpeed(nav_input.Destination) + rand_wobble;
            break;
        }
        case AI_MOVEMENT_FLYING:
            speed = creature.GetMaxFlyingSpeed(nav_input.Destination);
            break;
        case AI_MOVEMENT_HOVER_SLOW:
            speed = creature.GetMaxHoverSpeedSlow(nav_input.Destination);
            break;
        case AI_MOVEMENT_HOVER_MEDIUM:
            speed = creature.GetMaxHoverSpeedMedium(nav_input.Destination);
            break;
        case AI_MOVEMENT_HOVER_FAST:
            speed = creature.GetMaxHoverSpeedFast(nav_input.Destination);
            break;
        case AI_MOVEMENT_NULL:
            speed = nav_input.Speed;
            break;
        default:
            FABLE_RETAIL_ASSERT(false); // FableWin reports "Unknown movement type".
            speed = 0.0f;
            break;
        }
    }

    Speed = speed;
    float distance_to_lod_centre;
    FABLE_RETAIL_ASSERT(PNavigator);
    FixtureNavigator& navigator = *PNavigator;
    bool high_priority = GetThingManager().IsNonScriptedEntitesPauseMode();
    distance_to_lod_centre = (GetParentThing().GetPos() - PeekWorld().GetGameLODCentre()).GetMagnitude();

    if (!force_los) {
        if (nav_input.Proximity > 0.0f) {
            output.NavResult = navigator.MoveToPosProximity(GetParentCreature().PeekPos(), nav_input.Destination,
                nav_input.Proximity, speed, output.MovementVector, avoid_dynamic_obstacles, !CanMoveThroughSolidObjects,
                reduce_speed_when_near, fail_on_dynamic_blockage, high_priority, ignore_path_preferability, distance_to_lod_centre);
        } else {
            output.NavResult = navigator.MoveToPos(GetParentCreature().PeekPos(), nav_input.Destination,
                speed, output.MovementVector, avoid_dynamic_obstacles, !CanMoveThroughSolidObjects,
                reduce_speed_when_near, fail_on_dynamic_blockage, high_priority, ignore_path_preferability, distance_to_lod_centre);
        }
    } else {
        FABLE_RETAIL_ASSERT(nav_input.Proximity > DELTA_NOTIONAL_ZERO);
        output.NavResult = navigator.MoveToNavLineOfSightProximity(GetParentCreature().PeekPos(), nav_input.Destination,
            nav_input.Proximity, speed, output.MovementVector, avoid_dynamic_obstacles, !CanMoveThroughSolidObjects,
            reduce_speed_when_near, fail_on_dynamic_blockage, high_priority, ignore_path_preferability, distance_to_lod_centre);
    }

    if (output.NavResult == NAV_REACHED_TARGET)
        SetGotNavigationTarget(false);

    FrameLastNavigated = -1;
    if (CalculatingNewRoute) {
        if (output.MovementVector.IsNonZero())
            CalculatingNewRoute = false;
    } else if (output.NavResult == NAV_MOVING_TO_TARGET) {
        FrameLastNavigated = GetWorld().GetFrame();
    }

    return output;
}

#undef FABLE_RETAIL_ASSERT

static bool Near(float a,float b) { return fabs(a-b)<0.00001f; }

static void CheckSpeed(EMovementType mode,float expected,FixtureCreature::Probe kind,int calls,
                       bool able,bool positive,bool check_random)
{
    FixtureRoute route;
    FixtureInput input;
    FixtureRandom dice;
    Random=&dice;
    dice.AddWobble=positive;
    input.MovementType=mode;
    route.NavigationTarget=input;
    route.Creature.Able=able;
    FixtureWorld::FrameReads=0;
    const FixtureRoute::CCreatureNavOutput out=route.GetNextNavPosOnRoute(input,false,true,false,true,false);
    assert(route.Navigator.SeenMode==FixtureNavigator::Direct);
    assert(route.Navigator.SeenFrom==route.Creature.Peek && route.Navigator.SeenDestination==input.Destination);
    assert(Near(route.Navigator.SeenDistance,5) && Near(route.Navigator.SeenSpeed,expected) && Near(route.Speed,expected));
    assert(route.Navigator.SeenFlags[0] && route.Navigator.SeenFlags[1] && !route.Navigator.SeenFlags[2]);
    assert(route.Navigator.SeenFlags[3] && !route.Navigator.SeenFlags[4] && !route.Navigator.SeenFlags[5]);
    assert(out.NavResult==NAV_MOVING_TO_TARGET && out.MovementVector==route.Navigator.ResultVector);
    assert(route.FrameLastNavigated==126 && FixtureWorld::FrameReads==1);
    assert(route.GotNavigationTarget && !route.CalculatingNewRoute);
    assert(route.Creature.CallCount==calls);
    for(int i=0;i<calls;++i)
        assert(route.Creature.Calls[i]==kind);
    if(check_random) {
        assert(dice.Calls==2 && dice.Seed==11 && Near(dice.Limit,4));
    } else {
        assert(dice.Calls==0 && dice.Seed==2);
    }
}

static void CheckPath(FixtureNavigator::Mode expected,float proximity,bool ignore,bool force,bool paused)
{
    FixtureRoute route;
    FixtureInput input;
    input.Proximity=proximity;
    route.NavigationTarget=input;
    route.Manager.Paused=paused;
    route.CanMoveThroughSolidObjects=true;
    route.GetNextNavPosOnRoute(input,force,false,true,false,ignore);
    assert(route.Navigator.SeenMode==expected);
    assert(Near(route.Navigator.SeenProximity,expected==FixtureNavigator::Direct?0:proximity));
    assert(!route.Navigator.SeenFlags[0] && !route.Navigator.SeenFlags[1] && route.Navigator.SeenFlags[2]);
    assert(!route.Navigator.SeenFlags[3] && route.Navigator.SeenFlags[4]==paused && route.Navigator.SeenFlags[5]==ignore);
}

static void CheckState(bool got_before,bool calculating_before,bool changed,ENavigatorReturn result,
                       float movement,bool got_after,bool calculating_after,long frame)
{
    FixtureRoute route;
    FixtureInput input;
    route.NavigationTarget=input;
    route.GotNavigationTarget=got_before;
    route.CalculatingNewRoute=calculating_before;
    route.Navigator.Result=result;
    route.Navigator.ResultVector=FixtureVector(movement,0,0);
    if(changed)
        input.Destination.Z+=1;
    FixtureWorld::FrameReads=0;
    const FixtureRoute::CCreatureNavOutput out=route.GetNextNavPosOnRoute(input,false,false,false,false,false);
    assert(out.NavResult==result && out.MovementVector==route.Navigator.ResultVector);
    assert(route.GotNavigationTarget==got_after && route.CalculatingNewRoute==calculating_after);
    assert(route.FrameLastNavigated==frame && FixtureWorld::FrameReads==(frame>=0?1:0));
}

static void CheckRequestEpsilon()
{
    FixtureInput ref;
    ref.Destination=FixtureVector(0,0,0);
    FixtureInput probe=ref;
    probe.Destination.Y=DELTA_NOTIONAL_ZERO;
    assert(probe==ref);
    probe.Destination.Y=DELTA_NOTIONAL_ZERO*1.001f;
    assert(probe!=ref);
    probe=ref;
    probe.Proximity=DELTA_NOTIONAL_ZERO;
    assert(probe!=ref);
    probe=ref;
    probe.Speed+=0.25f;
    assert(probe!=ref);
    ref.MovementType=probe.MovementType=AI_MOVEMENT_FLYING;
    assert(probe==ref);
    probe.MovementType=AI_MOVEMENT_RUNNING;
    assert(probe!=ref);
}
}

int main()
{
    using namespace RouteFixture;
    CheckSpeed(AI_MOVEMENT_NULL,3,FixtureCreature::Walk,0,true,false,false);
    CheckSpeed(AI_MOVEMENT_SNEAKING,2,FixtureCreature::Walk,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_SLOW_WALKING,2,FixtureCreature::Walk,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_WALKING,4,FixtureCreature::Walk,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_JOGGING,0,FixtureCreature::Walk,0,true,false,false);
    CheckSpeed(AI_MOVEMENT_RUNNING,10,FixtureCreature::Run,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_NON_CONSTANT_RUNNING,8.5f,FixtureCreature::Run,2,true,false,true);
    CheckSpeed(AI_MOVEMENT_NON_CONSTANT_RUNNING,11.5f,FixtureCreature::Run,2,true,true,true);
    CheckSpeed(AI_MOVEMENT_FLYING,12,FixtureCreature::Fly,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_HOVER_SLOW,6,FixtureCreature::HoverSlow,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_HOVER_MEDIUM,8,FixtureCreature::HoverMedium,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_HOVER_FAST,11,FixtureCreature::HoverFast,1,true,false,false);
    CheckSpeed(AI_MOVEMENT_NON_CONSTANT_RUNNING,0,FixtureCreature::Run,0,false,true,false);
    CheckPath(FixtureNavigator::Direct,0,false,false,false);
    CheckPath(FixtureNavigator::Direct,-0.25f,true,false,true);
    CheckPath(FixtureNavigator::Proximity,0.25f,true,false,true);
    CheckPath(FixtureNavigator::LineOfSight,0.25f,false,true,false);
    CheckState(true,false,true,NAV_MOVING_TO_TARGET,0,false,true,-1);
    CheckState(true,false,true,NAV_MOVING_TO_TARGET,1,false,false,-1);
    CheckState(false,false,false,NAV_MOVING_TO_TARGET,0,false,true,-1);
    CheckState(true,true,false,NAV_MOVING_TO_TARGET,0.00005f,true,true,-1);
    CheckState(true,true,false,NAV_MOVING_TO_TARGET,0.0002f,true,false,-1);
    CheckState(true,false,false,NAV_REACHED_TARGET,1,false,false,-1);
    CheckState(true,false,false,NAV_CANNOT_REACH_TARGET,1,true,false,-1);
    CheckRequestEpsilon();
    puts("006cbac0_TEST PASS");
    return 0;
}
