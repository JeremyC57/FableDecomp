// Leaf: ?Initialise@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_MATERIALISED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_GETROTATION
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_STARTSCREENFADEOUT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM

#include "fable_assert.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimComponentCombatMisc.h"
#include "engine/CAnimComponentCombatFlourishTargetOffset.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CRGBColour.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdown.h"
#include "engine/GFAngles.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/GFIsNonZero.h"
#include "engine/GFSqr.h"
#include "engine/ThingAlive.h"

void CCreatureAction_InterruptableMidAttackAutoTurn::Initialise()
{
    FABLE_RETAIL_ASSERT(PCreature->IsPlayerCharacter());
    FABLE_RETAIL_ASSERT(RequiredFacing.GetSquaredMagnitude() < GFSqr(1.0f + DELTA_NOTIONAL_ZERO));

    SetCombatAnimation("STRIKE_MEDIUM_FRONT");
    C3DVector player_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    float dot_result = player_facing.Dot(RequiredFacing);
    if (dot_result < -1.0f)
        dot_result = -1.0f;
    else if (dot_result > 1.0f)
        dot_result = 1.0f;
    float rotation_angle = (GFArcCos(dot_result)) * GFGetSign(RequiredFacing.Cross(player_facing).Z);
    SetupTurningAnimation(rotation_angle);
    CCombatActionBase::Initialise();

    const CAnimationEntry* combat_anim = GetPAnimationEntry().Get();
    float anim_rotated_angle;
    combat_anim->GetRotationInAnimation(anim_rotated_angle);
    float delta_angle = anim_rotated_angle - rotation_angle;
    C3DVector new_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    new_facing.Rotate(C3DVector(0.0f, 0.0f, 1.0f), -delta_angle);
    PCreature->GetPhysicsTC()->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), new_facing));

    if (!GetPMeleeAbility().IsNull()) {
        CTCCombat* ptc_combat;
        if (PCreature->GetTC(&ptc_combat))
            ptc_combat->SetIsInMiddleOfFlourishAction(true);
    }

    const CAnimComponentCombatMisc* pcombat;
    combat_anim->GetComponent(&pcombat);
    if (pcombat->IsMeleeFlourish()) {
        float fade_out_time = 0.1f;
        float fade_in_time = 0.1f;
        float duration = 0.25f;
        CMainGameComponent::Get()->GetDisplayEngine().StartScreenFadeOut(fade_out_time, fade_in_time,
            CRGBColour(255, 255, 255), duration);

        const CAnimComponentCombatFlourishTargetOffset* poffset;
        combat_anim->GetComponent(&poffset);
        if (poffset->IsTargetOffset() && IS_THING_ALIVE(PTarget)) {
            C2DVector offset_vector = poffset->GetTargetOffsetVector();
            const float RADIAL_DISTANCE_OFF_FROM_CREATURE = offset_vector.X;
            const float ANGLE_OFF_CREATURE_FACING = offset_vector.Y;
            CTCPhysicsBase* ptc_phys = PCreature->GetPhysicsTC();
            C3DVector pos = ptc_phys->GetPosition();
            C3DVector facing = ptc_phys->GetFacingVector();
            C3DVector perpendicular = facing.CrossWithUp();
            FABLE_RETAIL_ASSERT(IS_THING_ALIVE(PTarget));
            CTCPhysicsBase* ptc_target_phys = PTarget->GetPhysicsTC();
            C3DVector line_to_me = (facing * (float)GFCos(ANGLE_OFF_CREATURE_FACING) +
                perpendicular * (float)GFSin(ANGLE_OFF_CREATURE_FACING)) * RADIAL_DISTANCE_OFF_FROM_CREATURE;
            ptc_target_phys->SetPosition(pos + line_to_me);
            ptc_target_phys->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), -line_to_me));
        }

        const CAnimComponentStrikeResponseAnim* presponse_anim;
        combat_anim->GetComponent(&presponse_anim);
        if (presponse_anim->GetResponseAnimName() != "") {
            FABLE_RETAIL_ASSERT((PTarget->GetTypeFlags() & 8) > 0);
            CThingCreatureBase* ptarget_creature = GFDebugPDynamicCast(PTarget.Get(), static_cast<CThingCreatureBase*>(0));
            ptarget_creature->SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdown(
                *ptarget_creature, PCreature.Get(), presponse_anim->GetResponseAnimName()));
        }
    }
}
