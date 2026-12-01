#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>

#define FABLE_PORTABLE
#include "fable_assert.h"

static const double TestTwoPi = 6.2831854820251465;
static bool Near(double a, double b) { return std::fabs(a - b) < 0.00001; }
static float GFArcCos(double x) { return static_cast<float>(std::acos(x) * 0.15915494f); }
static long GFGetSign(float x) { return x < 0.0f ? -1 : 1; }
static double GFSin(float angle) { return std::sin(angle * TestTwoPi); }
static double GFCos(float angle) { return std::cos(angle * TestTwoPi); }

struct Fixture3DVector {
    float X;
    float Y;
    float Z;
    Fixture3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {}
    Fixture3DVector operator+(const Fixture3DVector& other) const
    {
        return Fixture3DVector(X + other.X, Y + other.Y, Z + other.Z);
    }
    Fixture3DVector operator*(float factor) const { return Fixture3DVector(X*factor, Y*factor, Z*factor); }
    Fixture3DVector operator-() const { return Fixture3DVector(-X,-Y,-Z); }
    float Dot(const Fixture3DVector& other) const { return X*other.X + Y*other.Y + Z*other.Z; }
    Fixture3DVector Cross(const Fixture3DVector& other) const
    {
        return Fixture3DVector(Y*other.Z-Z*other.Y, Z*other.X-X*other.Z, X*other.Y-Y*other.X);
    }
    Fixture3DVector CrossWithUp() const { return Fixture3DVector(Y,-X,0); }
    void Rotate(const Fixture3DVector& axis, float angle)
    {
        assert(axis.X == 0 && axis.Y == 0 && axis.Z == 1);
        const double c = GFCos(angle);
        const double s = GFSin(angle);
        const float new_x = static_cast<float>(X*c - Y*s);
        Y = static_cast<float>(X*s + Y*c);
        X = new_x;
    }
};

struct Fixture2DVector {
    float X;
    float Y;
    Fixture2DVector(float x, float y) : X(x), Y(y) {}
};

struct FixtureRightHandedSet {
    Fixture3DVector Up;
    Fixture3DVector Forward;
    FixtureRightHandedSet(const Fixture3DVector& up, const Fixture3DVector& forward)
        : Up(up), Forward(forward) {}
};

struct FixtureRGBColour {
    unsigned char R,G,B,A;
    FixtureRGBColour(unsigned char r,unsigned char g,unsigned char b) : R(r),G(g),B(b),A(255) {}
};

struct FixtureTCPhysicsBase {
    Fixture3DVector Position;
    Fixture3DVector Facing;
    unsigned SetPositionCalls;
    unsigned SetRHSetCalls;
    FixtureTCPhysicsBase() : Position(10,20,30), Facing(1,0,0), SetPositionCalls(0), SetRHSetCalls(0) {}
    Fixture3DVector GetFacingVector() const { return Facing; }
    const Fixture3DVector& GetPosition() const { return Position; }
    void SetPosition(const Fixture3DVector& pos)
    {
        ++SetPositionCalls;
        Position = pos;
    }
    void SetRHSet(const FixtureRightHandedSet& frame)
    {
        ++SetRHSetCalls;
        assert(frame.Up.X == 0 && frame.Up.Y == 0 && frame.Up.Z == 1);
        Facing = frame.Forward;
    }
};

struct FixtureTCCombat {
    bool Flourish;
    FixtureTCCombat() : Flourish(false) {}
    void SetIsInMiddleOfFlourishAction(bool yes) { Flourish = yes; }
};

struct AnimationName {
    const char* Text;
    AnimationName(const char* name) : Text(name) {}
    bool operator!=(const char* other) const { return std::strcmp(Text,other)!=0; }
};

struct FixtureAnimComponentCombatMisc {
    bool Flourish;
    explicit FixtureAnimComponentCombatMisc(bool flourish) : Flourish(flourish) {}
    bool IsMeleeFlourish() const { return Flourish; }
};

struct FixtureAnimComponentCombatFlourishTargetOffset {
    bool SetOffset;
    Fixture2DVector Offset;
    explicit FixtureAnimComponentCombatFlourishTargetOffset(bool apply) : SetOffset(apply), Offset(4,0.25f) {}
    bool IsTargetOffset() const { return SetOffset; }
    const Fixture2DVector& GetTargetOffsetVector() const { return Offset; }
};

struct FixtureAnimComponentStrikeResponseAnim {
    const char* Name;
    explicit FixtureAnimComponentStrikeResponseAnim(bool respond) : Name(respond ? "knockdown" : "") {}
    AnimationName GetResponseAnimName() const { return Name; }
};

struct FixtureAnimationEntry {
    float Rotation;
    FixtureAnimComponentCombatMisc Misc;
    FixtureAnimComponentCombatFlourishTargetOffset Offset;
    FixtureAnimComponentStrikeResponseAnim Response;
    mutable unsigned Lookups;
    FixtureAnimationEntry(float rotation,bool flourish,bool offset,bool response)
        : Rotation(rotation), Misc(flourish), Offset(offset), Response(response), Lookups(0) {}
    void GetRotationInAnimation(float& rotation) const { rotation = Rotation; }
    void GetComponent(const FixtureAnimComponentCombatMisc** out) const
    {
        assert(Lookups == 0);
        ++Lookups;
        *out = &Misc;
    }
    void GetComponent(const FixtureAnimComponentCombatFlourishTargetOffset** out) const
    {
        assert(Lookups == 1);
        ++Lookups;
        *out = &Offset;
    }
    void GetComponent(const FixtureAnimComponentStrikeResponseAnim** out) const
    {
        assert(Lookups == 2);
        ++Lookups;
        *out = &Response;
    }
};

struct FixtureDisplayEngine {
    unsigned Calls;
    FixtureDisplayEngine() : Calls(0) {}
    void StartScreenFadeOut(float fade_out,float fade_in,FixtureRGBColour rgb,float duration)
    {
        assert(Near(fade_out,.1) && Near(fade_in,.1) && Near(duration,.25));
        assert(rgb.R == 255 && rgb.G == 255 && rgb.B == 255 && rgb.A == 255);
        ++Calls;
    }
};

struct FixtureMainGameComponent {
    FixtureDisplayEngine DisplayEngine;
    static FixtureMainGameComponent* Instance;
    static FixtureMainGameComponent* Get() { return Instance; }
    FixtureDisplayEngine& GetDisplayEngine() { return DisplayEngine; }
};
FixtureMainGameComponent* FixtureMainGameComponent::Instance;

class FixtureThingCreatureBase;

struct FixtureCombatAction_GenericStrikeResponseKnockdown {
    FixtureThingCreatureBase* Creature;
    const FixtureThingCreatureBase* Hitter;
    AnimationName Name;
    FixtureCombatAction_GenericStrikeResponseKnockdown(FixtureThingCreatureBase& creature,
        const FixtureThingCreatureBase* hitter, AnimationName name)
        : Creature(&creature), Hitter(hitter), Name(name) {}
};

class FixtureThingCreatureBase {
public:
    FixtureTCPhysicsBase Physics;
    FixtureTCCombat Combat;
    bool HasCombat;
    bool Dead;
    unsigned SetActionCalls;
    explicit FixtureThingCreatureBase(bool has_combat = false)
        : HasCombat(has_combat), Dead(false), SetActionCalls(0) {}
    FixtureTCPhysicsBase* GetPhysicsTC() { return &Physics; }
    bool GetTC(FixtureTCCombat** out)
    {
        if (HasCombat)
            *out = &Combat;
        return HasCombat;
    }
    void SetCurrentAction(const FixtureCombatAction_GenericStrikeResponseKnockdown& action)
    {
        assert(action.Creature == this && action.Hitter && action.Hitter != this);
        assert(std::strcmp(action.Name.Text,"knockdown") == 0);
        ++SetActionCalls;
    }
};

template<class T> struct FixturePointer {
    T* Address;
    explicit FixturePointer(T* object = 0) : Address(object) {}
    T* operator->() const { assert(Address); return Address; }
    T* Get() const { return Address; }
};

static bool IS_THING_ALIVE(const FixturePointer<FixtureThingCreatureBase>& target)
{
    return target.Get() && !target->Dead;
}

template<class A,class B> static B* GFDebugPDynamicCast(A* object, B*)
{
    return static_cast<B*>(object);
}

struct FixtureMeleeAbility {
    bool Present;
    explicit FixtureMeleeAbility(bool present) : Present(present) {}
    bool IsNull() const { return !Present; }
};

struct FixtureCombatActionBase {
    FixturePointer<FixtureThingCreatureBase> PCreature;
    FixturePointer<FixtureThingCreatureBase> PTarget;
    FixturePointer<FixtureAnimationEntry> Animation;
    bool HasAbility;
    unsigned State;
    float Turn;
    FixtureCombatActionBase(FixtureThingCreatureBase& player,FixtureThingCreatureBase* target,
        FixtureAnimationEntry& animation,bool has_ability)
        : PCreature(&player), PTarget(target), Animation(&animation), HasAbility(has_ability), State(0), Turn(0) {}
    void SetCombatAnimation(const char* name)
    {
        assert(State == 0 && std::strcmp(name,"STRIKE_MEDIUM_FRONT")==0);
        ++State;
    }
    void SetupTurningAnimation(float angle)
    {
        assert(State == 1);
        ++State;
        Turn = angle;
    }
    void Initialise()
    {
        assert(State == 2);
        ++State;
    }
    const FixturePointer<FixtureAnimationEntry>& GetPAnimationEntry() const { return Animation; }
    FixtureMeleeAbility GetPMeleeAbility() const { return FixtureMeleeAbility(HasAbility); }
};

struct FixtureAutoTurn : FixtureCombatActionBase {
    Fixture3DVector RequiredFacing;
    FixtureAutoTurn(FixtureThingCreatureBase& player,FixtureThingCreatureBase* target,
        FixtureAnimationEntry& animation,bool has_ability,const Fixture3DVector& facing)
        : FixtureCombatActionBase(player,target,animation,has_ability), RequiredFacing(facing) {}
    void Initialise();
};

void FixtureAutoTurn::Initialise()
{
    FABLE_RETAIL_ASSERT(PCreature->IsPlayerCharacter());
    FABLE_RETAIL_ASSERT(RequiredFacing.GetSquaredMagnitude() < GFSqr(1.0f + DELTA_NOTIONAL_ZERO));

    SetCombatAnimation("STRIKE_MEDIUM_FRONT");
    Fixture3DVector player_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    float dot_result = player_facing.Dot(RequiredFacing);
    if (dot_result < -1.0f)
        dot_result = -1.0f;
    else if (dot_result > 1.0f)
        dot_result = 1.0f;
    float rotation_angle = (GFArcCos(dot_result)) * GFGetSign(RequiredFacing.Cross(player_facing).Z);
    SetupTurningAnimation(rotation_angle);
    FixtureCombatActionBase::Initialise();

    const FixtureAnimationEntry* combat_anim = GetPAnimationEntry().Get();
    float anim_rotated_angle;
    combat_anim->GetRotationInAnimation(anim_rotated_angle);
    float delta_angle = anim_rotated_angle - rotation_angle;
    Fixture3DVector new_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    new_facing.Rotate(Fixture3DVector(0.0f, 0.0f, 1.0f), -delta_angle);
    PCreature->GetPhysicsTC()->SetRHSet(FixtureRightHandedSet(Fixture3DVector(0.0f, 0.0f, 1.0f), new_facing));

    if (!GetPMeleeAbility().IsNull()) {
        FixtureTCCombat* ptc_combat;
        if (PCreature->GetTC(&ptc_combat))
            ptc_combat->SetIsInMiddleOfFlourishAction(true);
    }

    const FixtureAnimComponentCombatMisc* pcombat;
    combat_anim->GetComponent(&pcombat);
    if (pcombat->IsMeleeFlourish()) {
        float fade_out_time = 0.1f;
        float fade_in_time = 0.1f;
        float duration = 0.25f;
        FixtureMainGameComponent::Get()->GetDisplayEngine().StartScreenFadeOut(fade_out_time, fade_in_time,
            FixtureRGBColour(255, 255, 255), duration);

        const FixtureAnimComponentCombatFlourishTargetOffset* poffset;
        combat_anim->GetComponent(&poffset);
        if (poffset->IsTargetOffset() && IS_THING_ALIVE(PTarget)) {
            Fixture2DVector offset_vector = poffset->GetTargetOffsetVector();
            const float RADIAL_DISTANCE_OFF_FROM_CREATURE = offset_vector.X;
            const float ANGLE_OFF_CREATURE_FACING = offset_vector.Y;
            FixtureTCPhysicsBase* ptc_phys = PCreature->GetPhysicsTC();
            Fixture3DVector pos = ptc_phys->GetPosition();
            Fixture3DVector facing = ptc_phys->GetFacingVector();
            Fixture3DVector perpendicular = facing.CrossWithUp();
            FABLE_RETAIL_ASSERT(IS_THING_ALIVE(PTarget));
            FixtureTCPhysicsBase* ptc_target_phys = PTarget->GetPhysicsTC();
            Fixture3DVector line_to_me = (facing * (float)GFCos(ANGLE_OFF_CREATURE_FACING) +
                perpendicular * (float)GFSin(ANGLE_OFF_CREATURE_FACING)) * RADIAL_DISTANCE_OFF_FROM_CREATURE;
            ptc_target_phys->SetPosition(pos + line_to_me);
            ptc_target_phys->SetRHSet(FixtureRightHandedSet(Fixture3DVector(0.0f, 0.0f, 1.0f), -line_to_me));
        }

        const FixtureAnimComponentStrikeResponseAnim* presponse_anim;
        combat_anim->GetComponent(&presponse_anim);
        if (presponse_anim->GetResponseAnimName() != "") {
            FABLE_RETAIL_ASSERT((PTarget->GetTypeFlags() & 8) > 0);
            FixtureThingCreatureBase* ptarget_creature = GFDebugPDynamicCast(PTarget.Get(), static_cast<FixtureThingCreatureBase*>(0));
            ptarget_creature->SetCurrentAction(FixtureCombatAction_GenericStrikeResponseKnockdown(
                *ptarget_creature, PCreature.Get(), presponse_anim->GetResponseAnimName()));
        }
    }
}

struct Check {
    float RequiredX;
    float RequiredY;
    float AnimationRotation;
    float Turn;
    bool Ability;
    bool Combat;
    bool Flourish;
    bool Offset;
    int Target;
    bool Response;
};

int main()
{
    const Check checks[] = {
        {1,0,0.125f,0, false,false,false,false,1,false},
        {0,1,0,-0.25f, false,false,false,false,1,false},
        {0,-1,0,0.25f, false,false,false,false,1,false},
        {1.001f,0,0,0, false,false,false,false,1,false},
        {-1.001f,0,0,0.5f, false,false,false,false,1,false},
        {1,0,0,0, true,false,false,false,1,false},
        {1,0,0,0, false,true,false,false,1,false},
        {1,0,0,0, true,true,false,true,1,true},
        {1,0,0,0, true,true,true,false,1,true},
        {1,0,0,0, false,true,true,true,0,false},
        {1,0,0,0, false,true,true,true,2,false},
        {1,0,0,0, false,false,true,true,1,false},
        {1,0,0,0, true,true,true,true,1,true}
    };
    for (unsigned i = 0; i < sizeof(checks)/sizeof(checks[0]); ++i) {
        const Check& c = checks[i];
        FixtureThingCreatureBase player(c.Combat), target;
        target.Dead = c.Target == 2;
        FixtureAnimationEntry animation(c.AnimationRotation,c.Flourish,c.Offset,c.Response);
        FixtureMainGameComponent game;
        FixtureMainGameComponent::Instance = &game;
        FixtureAutoTurn action(player,c.Target ? &target : 0,animation,c.Ability,
            Fixture3DVector(c.RequiredX,c.RequiredY,0));
        action.Initialise();
        assert(action.State == 3 && Near(action.Turn,c.Turn));
        assert(player.Physics.SetRHSetCalls == 1 && player.Physics.SetPositionCalls == 0);
        assert(player.Combat.Flourish == (c.Ability && c.Combat));
        assert(Near(player.Physics.Facing.X,std::cos((c.Turn-c.AnimationRotation)*TestTwoPi)));
        assert(Near(player.Physics.Facing.Y,std::sin((c.Turn-c.AnimationRotation)*TestTwoPi)));
        assert(game.DisplayEngine.Calls == (c.Flourish ? 1u : 0u));
        assert(animation.Lookups == (c.Flourish ? 3u : 1u));
        bool placed = c.Flourish && c.Offset && c.Target == 1;
        assert(target.Physics.SetPositionCalls == (placed ? 1u : 0u));
        assert(target.Physics.SetRHSetCalls == (placed ? 1u : 0u));
        assert(target.SetActionCalls == (c.Flourish && c.Response ? 1u : 0u));
        if (placed) {
            assert(Near(target.Physics.Position.X,10) && Near(target.Physics.Position.Y,16));
            assert(Near(target.Physics.Position.Z,30));
            assert(Near(target.Physics.Facing.X,0) && Near(target.Physics.Facing.Y,4));
        }
    }
    std::printf("0087d590_TEST PASS\n");
    return 0;
}
