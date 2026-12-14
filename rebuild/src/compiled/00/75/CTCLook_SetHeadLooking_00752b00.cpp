// Leaf: ?SetHeadLooking@CTCLook@@AAEXM_N0MM@Z
// Flags: /O2 /Oy /W3
// Option S owner (tc_look.obj): 0x00751FC0 IsWithinYZHeadRange, 0x00752B00 SetHeadLooking, in retail address order.
#define FABLE_RETAIL_CTCLOOK_RANGE_OWNER_PASS30
#define FABLE_RETAIL_CTCLOOK_SET_HEAD_LOOKING_PASS30
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#include "engine/CTCLook.h"
#include "fable_assert.h"

bool CTCLook::IsWithinYZHeadRange(float angle) {
    return angle <= GetHeadTurnRangeYZUp() && angle >= -GetHeadTurnRangeYZDown();
}
void CTCLook::SetHeadLooking(float speed, bool look_with_eyes, bool can_turn_body,
                             float angle_from_body_to_target_xy, float angle_from_body_to_target_yz)
{
    FABLE_RETAIL_ASSERT(PDef.Get());
    float angle_xy = 0.0f;
    float angle_yz = 0.0f;
    bool outside_head_turn_range_xy = false;
    bool outside_head_turn_range_yz = false;
    if (look_with_eyes) {
        if (GFIsSignedAngleWithinRange(angle_from_body_to_target_xy, GetEyesTurnRangeXY()))
            angle_xy = 0.0f;
        else if (GFIsSignedAngleWithinRange(angle_from_body_to_target_xy, GetHeadTurnRangeXY()))
            angle_xy = angle_from_body_to_target_xy - GFGetSign(angle_from_body_to_target_xy) * GetEyesTurnRangeXY() * 0.5f;
        else
            outside_head_turn_range_xy = true;
        if (GFIsSignedAngleWithinRange(angle_from_body_to_target_yz, GetEyesTurnRangeYZ()))
            angle_yz = 0.0f;
        else if (IsWithinYZHeadRange(angle_from_body_to_target_yz))
            angle_yz = angle_from_body_to_target_yz - GFGetSign(angle_from_body_to_target_yz) * GetEyesTurnRangeYZ() * 0.5f;
        else
            outside_head_turn_range_yz = true;
    } else {
        if (GFIsSignedAngleWithinRange(angle_from_body_to_target_xy, GetHeadTurnRangeXY()))
            angle_xy = angle_from_body_to_target_xy;
        else
            outside_head_turn_range_xy = true;
        if (IsWithinYZHeadRange(angle_from_body_to_target_yz))
            angle_yz = angle_from_body_to_target_yz;
        else
            outside_head_turn_range_yz = true;
    }

    if (outside_head_turn_range_xy) {
        if (can_turn_body || (fabs(angle_from_body_to_target_xy) < GetHeadTurnRangeXY() * 0.5f * 1.1f &&
                              HeadAngleRelToBodyXY > GetHeadTurnRangeXY() * 0.5f * 0.9f)) {
            angle_xy = GFGetSign(angle_from_body_to_target_xy) * GetHeadTurnRangeXY() * 0.5f;
            outside_head_turn_range_xy = false;
        }
    }
    if (outside_head_turn_range_xy) {
        CentreHead();
        return;
    } else if (outside_head_turn_range_yz) {
        angle_yz = angle_from_body_to_target_yz > 0 ? GetHeadTurnRangeYZUp() : -GetHeadTurnRangeYZDown();
    }

    bool dest_reached = true;
    float rel_angle_difference_xy = GFGetSignedAngleDifference(angle_xy, HeadAngleRelToBodyXY);
    float rel_angle_difference_yz = GFGetSignedAngleDifference(angle_yz, HeadAngleRelToBodyYZ);
    if (!GFIsSignedAngleWithinRange(rel_angle_difference_xy, DELTA_NOTIONAL_ZERO)) {
        ChangeHeadAngleXY(angle_xy, speed);
        dest_reached = false;
    }
    if (!GFIsSignedAngleWithinRange(rel_angle_difference_yz, DELTA_NOTIONAL_ZERO)) {
        ChangeHeadAngleYZ(angle_yz, speed);
        dest_reached = false;
    }
    if (dest_reached) {
        TargetAcquired = true;
        SetHeadTurnState(HeadTurnState | 8);
        HeadVelocityXY = 0;
        HeadVelocityYZ = 0;
    }
}
