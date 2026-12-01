// Flags:
// Leaf: ?GetNextNavPosOnRoute@CTCCreatureNavigation@@QAE?AVCCreatureNavOutput@1@ABVCNavigationInput@@_N1111@Z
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

CTCCreatureNavigation::CCreatureNavOutput CTCCreatureNavigation::GetNextNavPosOnRoute(
    const CNavigationInput& nav_input, bool force_los, bool avoid_dynamic_obstacles,
    bool reduce_speed_when_near, bool fail_on_dynamic_blockage, bool ignore_path_preferability)
{
    CThingCreatureBase& creature = GetParentCreature();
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
    CNavigatorBase& navigator = *PNavigator;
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
