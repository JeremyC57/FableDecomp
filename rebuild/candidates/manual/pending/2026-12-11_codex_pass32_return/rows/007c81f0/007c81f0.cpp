// Leaf: ?OnCollision@CTCHitOnCollision@@QAEXABVC3DVector@@0AAVCThing@@@Z
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_SETWEAPON
#define FABLE_RETAIL_CHITPARAMETERS_SETBLOCKABLE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCPhysicsBase.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// The mapped 00789238 constructor is a size-optimised, frame-pointer owner.
#include "engine/CHitParameters.h"
#pragma optimize("", on)
#include "engine/CTCSolidToThing.h"
#include "engine/CTCHitOnCollision.h"
#include "stlport/fable_algorithm.h"

// Ego_d names the unused editor-local blocked alongside doHit.
void CTCHitOnCollision::OnCollision(const C3DVector& collide_pos, const C3DVector& collision_normal, CThing& target)
{
    if (target.GetTypeFlags() & 8) {
        CThingGameObject& targetGameObject = *GFDebugDynamicCast(&target, (CThingGameObject*)0);
        if (std::find(CollidedList.begin(), CollidedList.end(), &targetGameObject) == CollidedList.end()) {
            bool doHit = true;
            if (DontHitWhenCombatAction) {
                CThingCreatureBase& creature = *GFDebugDynamicCast(&target, (CThingCreatureBase*)0);
                const CCreatureActionBase* pAction = creature.PeekPCurrentAction();
                if (pAction && pAction->IsStrikeAction())
                    doHit = false;
            }
            if (doHit) {
                C3DVector hit_direction(collision_normal);
                C3DVector hit_pos(collide_pos);
                if (PushSideways) {
                    C3DVector left = GetParentThing().GetPhysicsTC()->GetFacingVector();
                    left.RotateXY(-0.25f);
                    C3DVector vector_to_target = target.GetPos() - GetParentThing().GetPos();
                    vector_to_target = vector_to_target.Normalise();
                    if (vector_to_target.Dot(left) > 0.0f) {
                        hit_direction = left;
                        hit_direction.RotateXY(0.5f);
                        hit_pos = target.GetPos() + hit_direction;
                    } else {
                        hit_direction = left;
                        hit_pos = target.GetPos() + hit_direction;
                    }
                }
                CHitParameters params(0, &GetParentThing(), 0, hit_pos, hit_direction, true, false, false, false);
                params.AddDamageWithAttribute(DAMAGE_MELEE, Damage);
                params.SetBlockable(Blockable);
                params.SetWeapon(GetParentThing());
                targetGameObject.OnHit(params);
                if (PassThroughIfBlocked || (!params.IsBlocked() && !params.IsHitNegated())) {
                    CollidedList.push_back(&targetGameObject);
                    if (!GetParentThing().HasTC(TCI_SOLID_TO_THING))
                        GetParentThing().AddTC("CTCSolidToThing", false, 0);
                    CTCSolidToThing* pTCSolidToThing;
                    if (GetParentThing().GetTC(&pTCSolidToThing))
                        pTCSolidToThing->AddThingNotSolidTo(&target);
                }
            }
        }
    }
}
