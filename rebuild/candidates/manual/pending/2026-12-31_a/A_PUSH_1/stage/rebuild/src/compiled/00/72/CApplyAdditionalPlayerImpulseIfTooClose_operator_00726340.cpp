// CApplyAdditionalPlayerImpulseIfTooClose::operator()(CThing* thing) const -- when the other thing overlaps the player vertically, is within the combined radius plus 0.1 in XY, both collide with things, it is pushable by the hero and the player's collision filter lets them collide: push it away from the player (harder the deeper the overlap) or, when on the same spot, along the player's velocity, turned by a random angle; a moving player also tells a creature it is being pushed
// Leaf: ??RCApplyAdditionalPlayerImpulseIfTooClose@@QBEXPAVCThing@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726340, 709 bytes (`ret 4`). Name: Ego_r.pdb 0x0073D030 and FableWin.pdb 0x0252A490 (tc_physics_controlled.obj);
//   the only caller is the for_each loop 0x00726610 (call at 0x00726627). FableWin.pdb has the text in tc_physics_helpers.inl, lines 241-298.
// Text: statement order of FableWin.exe 0x0252A490; local names as in the landed sibling 0x00727220. The shared headers replace the local models.
// Callees: CThing::GetPos 0x004C73D0, NCreatureMode::IsPhysicsPushableByHero 0x0085FD70, the const CVectorMap::LowerBound 0x004365B0 (inline PeekTC),
//   CTCSolidToThing::IsSolidToThing 0x00770DE0, CWorld::GetFrame 0x0049D870, CWorld::GetWorldSeed 0x0049D810, GFFloatRandom 0x004978A0,
//   C3DVector::RotateXY 0x00A14040, CThingAICreature::OnHeroPush 0x008328D0; CTCPhysicsBase virtuals CanCollideWithThings (+0xE4, twice),
//   IsPushableByHero (+0x14C), GetFacingVector (+0x118), ApplyControlledImpulse (+0x144).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ISSOLIDTOTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKMOVEMENTVECTOR
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_ONHEROPUSH_ONE
#define FABLE_RETAIL_NCREATUREMODE_PUSHABLEBYHERO_ONE
#define FABLE_RETAIL_CAPPLYADDITIONALPLAYERIMPULSEIFTOOCLOSE_HELPERS
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(fabs, sqrt)
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCSolidToThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/NCreatureMode.h"
#include "engine/CApplyAdditionalPlayerImpulseIfTooClose.h"

void CApplyAdditionalPlayerImpulseIfTooClose::operator()(CThing* thing) const
{
    C3DVector between = thing->GetPos() - Position;
    float vertical_distance_between = fabs(between.Z);
    between.Z = 0.0f;
    float min_radius = thing->GetPhysicsTC()->GetRadius() + Radius;
    if (vertical_distance_between < min_radius) {
        float tolerance_band = GetToleranceBand();
        float between_sq_mag = between.GetSquaredMagnitude();
        float radius_sq_mag = GFSqr(min_radius + tolerance_band);
        if (Owner.CanCollideWithThings() && thing->GetPhysicsTC()->CanCollideWithThings() && between_sq_mag < radius_sq_mag
            && thing->GetPhysicsTC()->IsPushableByHero() && NCreatureMode::IsPhysicsPushableByHero(*thing)) {
            const CTCSolidToThing* tc_solid_to_thing;
            if (Owner.GetParentThing().PeekTC(&tc_solid_to_thing) && !tc_solid_to_thing->IsSolidToThing(thing))
                return;
            float dist = 0.0f;
            if (between_sq_mag > 0.0001f) {
                float scale = 1.0f;
                float between_mag = GFRoot(between_sq_mag);
                dist = between_mag - min_radius;
                if (dist > 0.0f)
                    scale = (tolerance_band - dist) / tolerance_band;
                between /= between_mag;
                between *= scale * 0.2f;
            } else {
                between = Owner.GetFacingVector();
                between *= 0.1f;
            }
            const CWorld& world = CMainGameComponent::Get()->GetWorld();
            float plus_minus = (CWorld::GetFrame() % 2 == 0) ? -1.0f : 1.0f;
            float push_angle = GFFloatRandom(GetPushRotationExtentDegrees(), world.GetWorldSeed()) * plus_minus;
            float push_rotation_degrees = push_angle * (1.0f / 360.0f);
            between.RotateXY(plus_minus * push_rotation_degrees);
            thing->GetPhysicsTC()->ApplyControlledImpulse(between);
            if (thing->GetType() == 1 && (Owner.GetParentThing().GetTypeFlags() & 8)) {
                if (GFDebugPDynamicCast(&Owner.GetParentThing(), (const CThingCreatureBase*)0)->PeekMovementVector().GetSquaredMagnitude2D() > 0.0001f)
                    GFDebugPDynamicCast(thing, (CThingAICreature*)0)->OnHeroPush(Owner.GetParentThing(), tolerance_band - dist, between);
            }
        }
    }
}
