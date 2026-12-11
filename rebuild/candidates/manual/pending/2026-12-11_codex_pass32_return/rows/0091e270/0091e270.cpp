// Leaf: ?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ
#define FABLE_RETAIL_GFFASTONEOVERSQRT_PORTABLE_BITS_PASS26
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_HOVER_ENEMY_FLEEING_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CAIStateGroup_HoverAttack.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

#include "engine/CTCAIScratchpad.h"

bool CAIStateGroup_HoverAttack::IsEnemyRunningAway() const
{
    const CTCPerceiveThing* tc_perception;
    if (GetCreature().PeekTC(&tc_perception) && PTargetThing.Get() == tc_perception->GetPerceivedThing()) {
        C3DVector to_enemy = PTargetThing->GetPos() - GetCreature().GetPos();
        C3DVector enemy_movement = PTargetThing->GetPhysicsTC()->GetPosition() - PTargetThing->GetPhysicsTC()->GetLastPosition();
        enemy_movement.Normalise();
        if (enemy_movement.Dot(to_enemy) > 0.0f) {
            C3DVector enemy_facing = PTargetThing->GetPhysicsTC()->GetFacingVector();
            if (enemy_facing.Dot(to_enemy) > 0.0f) {
                float distance_between_sq = to_enemy.GetSquaredMagnitude();
                const CTCAIScratchpad* ptc_scratchpad;
                float give_up_distance_sq = 0.0f;
                if (GetCreature().PeekTC(&ptc_scratchpad))
                    give_up_distance_sq = GFSqr(ptc_scratchpad->GetCombatNearbyEnemyFleeingBreakOffRange());
                give_up_distance_sq = GFSqr(tc_perception->GetGiveUpChaseRadius());
                if (distance_between_sq > give_up_distance_sq)
                    return true;
            }
        }
    }
    return false;
}
