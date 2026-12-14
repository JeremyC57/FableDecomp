// CTCPhysicsStandard::PerformStepBasedMovement(std::vector<CThing*>& thing_list, C3DVector& current_pos) -- move the physics thing from current_pos along its velocity in steps of at most the step size, resolving object and landscape collisions after each step (a response recounts the remaining steps)
// Leaf: ?PerformStepBasedMovement@CTCPhysicsStandard@@IAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@AAVC3DVector@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E5880, 1210 bytes. Name: Ego_r + FableWin (protected). Codex pass 33 row (text read as data).
// Pass 33 kit g54: the row-local inline copy of CalculateNoStepsForStepBasedMovement moved to the shared
//   engine/CTCPhysicsStandardCalculateNoSteps.h (kit g53), so this row and its owner 0x008E52F0 expand one text and bind 0x008E52F0 by its
//   PDB spelling ?...@@IBEXMAAVC3DVector@@AAJJ@Z and the step size 0x012786A8 by its landed name.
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

#include "engine/CTCPhysicsStandardCalculateNoSteps.h"   // the inline body, shared with its owner 0x008E52F0 (pass 33 kit g53)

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
