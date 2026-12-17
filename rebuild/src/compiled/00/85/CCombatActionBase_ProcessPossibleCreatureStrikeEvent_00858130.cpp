// Leaf: ?ProcessPossibleCreatureStrikeEvent@CCombatActionBase@@IAEXMABU?$pair@VC3DVector@@V1@@std@@0AAVCThingGameObject@@@Z
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CTCHITLOCATIONS_TRIANGLE
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31
#define FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE
#include "engine/CHitParameters.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHitLocations.h"
#include "engine/CCombatActionBase.h"
namespace std { template<> void vector<C3DVector>::push_back(const C3DVector&); }
extern const float DELTA_NOTIONAL_ZERO;  // 0x0129BA3C (0.0001f, the engine's vector epsilon)
namespace NGlobalConsole { extern long GCombatActionHitThingsPauseFrames; }   // 0x013B86D0 (Ego_d)
namespace {
void __fastcall ProcessFramesRunningForOnHitWithParams(float& runningTime, float lastRunningTime,
    const std::pair<C3DVector, C3DVector>& previous, const std::pair<C3DVector, C3DVector>& current,
    const C3DVector& hitPosition);              // 0x00856040 (file-static)
}


extern bool g_ProcessFramesRunningForOnHit;
#include <math.h>

void CCombatActionBase::ProcessPossibleCreatureStrikeEvent(float attack_point_radius, const std::pair<C3DVector, C3DVector>& old_pos,
    const std::pair<C3DVector, C3DVector>& new_pos, CThingGameObject& possible_hit_thing)
{
    if (IsThingInStruckThingList(possible_hit_thing))
        return;
    CTCHitLocations* ptc_hit_locations;
    if (!possible_hit_thing.GetTC(TCI_HIT_LOCATIONS, &ptc_hit_locations))
        return;
    C3DVector collide_pos;
    C3DVector normal;
    NHitLocations::CHitLocation* phit_location;
    const C3DVector* tip;
    {
        std::vector<C3DVector> triangle;
        triangle.push_back(new_pos.first);
        tip = &new_pos.second;
        triangle.push_back(*tip);
        triangle.push_back(old_pos.first);
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithTriangle(triangle, collide_pos, normal, 0.25f);
    }
    if (!phit_location) {
        std::vector<C3DVector> triangle;
        triangle.push_back(*tip);
        triangle.push_back(old_pos.second);
        triangle.push_back(old_pos.first);
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithTriangle(triangle, collide_pos, normal, 0.25f);
    }
    if (phit_location) {
        GetPActiveStrikeEvent()->StruckThingList.push_back(&possible_hit_thing);
        if (!HasPerformedAction() && IsToPerformActionOnStrike() && PTarget.GetPItem() == &possible_hit_thing) {
            PerformAction();
            PerformedAction = true;
        }
        C3DVector hit_direction;
        hit_direction.X = tip->X - old_pos.second.X;
        hit_direction.Y = tip->Y - old_pos.second.Y;
        hit_direction.Z = tip->Z - old_pos.second.Z;
        if (hit_direction.Z * hit_direction.Z + hit_direction.Y * hit_direction.Y + hit_direction.X * hit_direction.X > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            hit_direction.AccurateNormalise();
        CThing* pweapon = GetWeaponUsedInStrikeAction();
        CHitParameters hit_params;
        possible_hit_thing.GetMeleeHitParameters(phit_location, *PCreature.operator->(), pweapon, collide_pos, hit_direction, hit_params);
        possible_hit_thing.OnHit(hit_params);
        if (PTarget.GetPItem() == &possible_hit_thing || (!(PTarget != 0 && !PTarget->IsDead()) && !HitThing))
            FrameUpdatePauseFrames = NGlobalConsole::GCombatActionHitThingsPauseFrames;
        HitThing = true;
        HitCreature = true;
        ProcessFramesRunningForOnHitWithParams(RunningTimeSeconds, LastRunningTimeSeconds, old_pos, new_pos, collide_pos);
    }
}

void CCombatActionBase::ProcessPossibleProneThingsStrikeEvent(float attack_point_radius, const std::pair<C3DVector, C3DVector>& old_pos,
    const std::pair<C3DVector, C3DVector>& new_pos, CThingGameObject& possible_hit_thing)
{
    if (IsThingInStruckThingList(possible_hit_thing))
        return;
    CTCHitLocations* ptc_hit_locations;
    if (!possible_hit_thing.GetTC(TCI_HIT_LOCATIONS, &ptc_hit_locations))
        return;
    C3DVector collide_pos;
    C3DVector normal;
    NHitLocations::CHitLocation* phit_location;
    {
        std::vector<C3DVector> triangle;
        triangle.push_back(new_pos.first);
        triangle.push_back(new_pos.second);
        triangle.push_back(old_pos.first);
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithTriangle(triangle, collide_pos, normal, 0.25f);
    }
    if (phit_location) {
        GetPActiveStrikeEvent()->StruckThingList.push_back(&possible_hit_thing);
        if (!HasPerformedAction() && IsToPerformActionOnStrike() && PTarget.GetPItem() == &possible_hit_thing) {
            PerformAction();
            PerformedAction = true;
        }
        if (PTarget.GetPItem() == &possible_hit_thing || (!(PTarget != 0 && !PTarget->IsDead()) && !HitThing))
            FrameUpdatePauseFrames = NGlobalConsole::GCombatActionHitThingsPauseFrames;
        HitThing = true;
        ProcessFramesRunningForOnHitWithParams(RunningTimeSeconds, LastRunningTimeSeconds, old_pos, new_pos, collide_pos);
    }
}

void CCombatActionBase::ProcessPossibleShotStrikeEvent(float attack_point_radius, const std::pair<C3DVector, C3DVector>& old_pos,
    const std::pair<C3DVector, C3DVector>& new_pos, CThingGameObject& possible_hit_thing)
{
    if (IsThingInStruckThingList(possible_hit_thing))
        return;
    CTCHitLocations* ptc_hit_locations;
    if (!possible_hit_thing.GetTC(TCI_HIT_LOCATIONS, &ptc_hit_locations))
        return;
    C3DVector collide_pos;
    C3DVector normal;
    NHitLocations::CHitLocation* phit_location;
    {
        std::vector<C3DVector> triangle;
        triangle.push_back(new_pos.first);
        triangle.push_back(new_pos.second);
        triangle.push_back(old_pos.first);
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithTriangle(triangle, collide_pos, normal, 0.25f);
    }
    if (phit_location) {
        GetPActiveStrikeEvent()->StruckThingList.push_back(&possible_hit_thing);
        C3DVector hit_direction;
        hit_direction.X = new_pos.first.X - old_pos.first.X;
        hit_direction.Y = new_pos.first.Y - old_pos.first.Y;
        hit_direction.Z = new_pos.first.Z - old_pos.first.Z;
        if (hit_direction.Z * hit_direction.Z + hit_direction.Y * hit_direction.Y + hit_direction.X * hit_direction.X > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            hit_direction.AccurateNormalise();
        CThing* pweapon = GetWeaponUsedInStrikeAction();
        CHitParameters hit_params;
        possible_hit_thing.GetMeleeHitParameters(phit_location, *PCreature.operator->(), pweapon, collide_pos, hit_direction, hit_params);
        possible_hit_thing.OnHit(hit_params);
        if (PTarget.GetPItem() == &possible_hit_thing || (!(PTarget != 0 && !PTarget->IsDead()) && !HitThing))
            FrameUpdatePauseFrames = NGlobalConsole::GCombatActionHitThingsPauseFrames;
        HitThing = true;
        ProcessFramesRunningForOnHitWithParams(RunningTimeSeconds, LastRunningTimeSeconds, old_pos, new_pos, collide_pos);
    }
}

void CCombatActionBase::ProcessPossibleObjectStrikeEvent(float attack_point_radius, const std::pair<C3DVector, C3DVector>& old_pos,
    const std::pair<C3DVector, C3DVector>& new_pos, CThingGameObject& possible_hit_thing)
{
    if (IsThingInStruckThingList(possible_hit_thing))
        return;
    CTCHitLocations* ptc_hit_locations;
    if (!possible_hit_thing.GetTC(TCI_HIT_LOCATIONS, &ptc_hit_locations))
        return;
    C3DVector collide_pos;
    C3DVector normal;
    NHitLocations::CHitLocation* phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(old_pos.first, new_pos.first, collide_pos, normal, 0.25f);
    if (!phit_location)
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(old_pos.second, new_pos.second, collide_pos, normal, 0.25f);
    if (!phit_location)
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(old_pos.first, new_pos.second, collide_pos, normal, 0.25f);
    if (!phit_location)
        phit_location = ptc_hit_locations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(old_pos.second, new_pos.first, collide_pos, normal, 0.25f);
    if (phit_location) {
        GetPActiveStrikeEvent()->StruckThingList.push_back(&possible_hit_thing);
        C3DVector hit_direction;
        hit_direction.X = new_pos.first.X - old_pos.first.X;
        hit_direction.Y = new_pos.first.Y - old_pos.first.Y;
        hit_direction.Z = new_pos.first.Z - old_pos.first.Z;
        if (hit_direction.Z * hit_direction.Z + hit_direction.Y * hit_direction.Y + hit_direction.X * hit_direction.X > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            hit_direction.AccurateNormalise();
        CThing* pweapon = GetWeaponUsedInStrikeAction();
        CHitParameters hit_params;
        possible_hit_thing.GetMeleeHitParameters(phit_location, *PCreature.operator->(), pweapon, collide_pos, hit_direction, hit_params);
        possible_hit_thing.OnHit(hit_params);
        if (PTarget.GetPItem() == &possible_hit_thing || (!(PTarget != 0 && !PTarget->IsDead()) && !HitThing))
            FrameUpdatePauseFrames = NGlobalConsole::GCombatActionHitThingsPauseFrames;
        HitThing = true;
        ProcessFramesRunningForOnHitWithParams(RunningTimeSeconds, LastRunningTimeSeconds, old_pos, new_pos, collide_pos);
    }
}
namespace {
void __fastcall ProcessFramesRunningForOnHitWithParams(float& running_time_secs, float last_running_time_secs,
                                                       const std::pair<C3DVector, C3DVector>& old_pos,
                                                       const std::pair<C3DVector, C3DVector>& new_pos,
                                                       const C3DVector& collide_pos)
{
    if (g_ProcessFramesRunningForOnHit) {
        C3DVector line;
        line = new_pos.second - old_pos.second;
        C3DVector line_offs;
        line_offs = collide_pos - old_pos.second;
        float sqr_mag = line.GetSquaredMagnitude();
        if (sqr_mag > DELTA_NOTIONAL_ZERO) {
            float frac = (float)fabs(line_offs.Dot(line)) / sqr_mag;
            float new_running_time_secs = last_running_time_secs + (running_time_secs - last_running_time_secs) * frac;
            if (new_running_time_secs < last_running_time_secs) new_running_time_secs = last_running_time_secs;
            else if (new_running_time_secs > running_time_secs) new_running_time_secs = running_time_secs;
            running_time_secs = new_running_time_secs;
        }
    }
}
}
