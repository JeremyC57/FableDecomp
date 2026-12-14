// CTCPhysicsStandard moves along its velocity, resolving object and landscape collisions at each step.
// Leaf: ?PerformStepBasedMovement@CTCPhysicsStandard@@IAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@AAVC3DVector@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
// Inline-budget: the initial step count expands. The two response paths call the same helper.
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_IMPULSE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CPHYSICSCOLLIDERESPONSE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C3DVECTOR

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#include <math.h>
#pragma intrinsic(fabs,sqrt)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#include "engine/ECollideType.h"
#include "engine/CThing.h"
#include "engine/CPhysicsCollideResponse.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsStandard.h"
#include "engine/CThingManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorldMap.h"
#include "engine/CEngineThemeDef.h"

inline void CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step,
                                                             long& no_interaction_steps, long no_steps_already_performed) const
{
    const float PHYSICS_SINGLE_STEP_DISTANCE = 0.15f;
    if (speed > PHYSICS_SINGLE_STEP_DISTANCE) {
        float fraction = PHYSICS_SINGLE_STEP_DISTANCE / speed;
        no_interaction_steps = (long)(1.0f / fraction - no_steps_already_performed);
        velocity_step *= fraction;
    } else if (no_steps_already_performed == 0 && speed > DELTA_NOTIONAL_ZERO) {
        no_interaction_steps = 1;
    } else {
        no_interaction_steps = 0;
    }
}

FABLE_FORCEINLINE bool RecoverFromIncorrectVerticalPlayerCollisions(bool is_player,const C3DVector& current_pos,
        const C3DVector& desired_pos,const CPhysicsCollideResponse& response)
{
    if (is_player) {
        C2DVector horizontal_movement(current_pos.X - desired_pos.X, current_pos.Y - desired_pos.Y);
        if (!horizontal_movement.IsNonZero() && fabs(response.CollideNormal.Z) < DELTA_NOTIONAL_ZERO) {
            const float& A = response.CollidePos.Z;
            const float& B = current_pos.Z;
            const float& C = desired_pos.Z;
            if ((A < B && A < C) || (A > B && A > C))
                return false;
        }
    }
    return true;
}

void CTCPhysicsStandard::PerformStepBasedMovement(std::vector<CThing*>& thing_list,C3DVector& current_pos)
{
    if (thing_list.size() || CanCollideWithLandscape()) {
        float speed = Velocity.GetMagnitude();
        C3DVector velocity(Velocity);
        C3DVector velocity_step(Velocity);
        CPhysicsCollideResponse response;
        long count = 0;
        long no_interaction_steps;
        CalculateNoStepsForStepBasedMovement(speed,velocity_step,no_interaction_steps,0);
        bool still_active = no_interaction_steps != 0;
        bool on_ground = false;
        bool hit_ground = false;
        bool is_player = GetParentThing().GetType() == THING_TYPE_PLAYER_CREATURE;
        while (still_active) {
            on_ground = false;
            C3DVector desired_pos = current_pos + velocity_step;
            bool collided = false;
            std::vector<CThing*>::iterator thing_it;
            for (thing_it = thing_list.begin(); thing_it != thing_list.end(); ++thing_it) {
                CThing* test_thing = *thing_it;
                CTCPhysicsBase* physics_tc = test_thing->GetPhysicsTC();
                if (HasCollidedWithThingFromTo(*physics_tc,current_pos,desired_pos,response)) {
                    if (IsCollisionWithThingToCauseResponse(*physics_tc)) {
                        response.Friction = 1.0f;
                        ModifyResponseForNearVerticalSlopes(response);
                        if (physics_tc->IsPhysicsMeshTypeCylinder() && is_player)
                            collided = ImpulseRespondToCollisonWithCylinder(response,velocity);
                        else if (RecoverFromIncorrectVerticalPlayerCollisions(is_player,current_pos,desired_pos,response)) {
                            collided = true;
                            RespondToCollision(response,velocity);
                        }
                        speed = velocity.GetMagnitude();
                        velocity_step = velocity;
                        CalculateNoStepsForStepBasedMovement(speed,velocity_step,no_interaction_steps,count);
                    }
                    UpdateCollisionGameInteractions(*test_thing,response);
                }
            }
            if (!collided && CanCollideWithLandscape() && HasCollidedWithLandscapeAt(desired_pos,response)) {
                on_ground = true;
                desired_pos = response.CollidePos;
                if (PeekWorldMap().IsPosInMap(response.CollidePos)) {
                    long str;
                    CDefPointer<const CEngineThemeDef> def;
                    GetDefinitionManager().GetDef(PeekWorldMap().GetStrongestEngineThemeAt(response.CollidePos,str), &def);
                    response.Friction = def->Friction;
                } else
                    response.Friction = 0;
                RespondToCollision(response,velocity);
                speed = velocity.GetMagnitude();
                velocity_step = velocity;
                CalculateNoStepsForStepBasedMovement(speed,velocity_step,no_interaction_steps,count);
                hit_ground = true;
                GetParentThing().OnCollision(COLLIDE_TYPE_MAP,response.CollidePos,response.CollideNormal,0);
            }
            ++count;
            if (!collided)
                current_pos = desired_pos;
            if (count >= no_interaction_steps)
                still_active = false;
        }
        OnGround = on_ground;
        Velocity = velocity;
        if (hit_ground)
            UpdateCollisionGroundIneractions(current_pos);
    } else
        current_pos += Velocity;
}
