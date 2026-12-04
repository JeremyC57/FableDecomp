// Leaf: ?Update@CPCMouseLook@NCameraModes@@UAEXXZ
// Flags: none
// Retail 00873E10. Sample mouse input, follow the locked target, and place the camera.
#define FABLE_RETAIL_PCMOUSELOOK_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_GETTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_DIVASSIGN_PASS26
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CPLAYER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPPLAYERINTERFACE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_CROSS_COMPONENTS_GROUPED
#define FABLE_RETAIL_PCMOUSELOOK_VIRTUAL_ACCESS_PASS26
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#include "engine/ECollideType.h"
#include "engine/NCameraModes_Types.h"
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/EGameAction.h"
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/EInputButtonEventType.h"
#undef FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/CGamePlayerInterface.h"
#include "engine/CMainGameComponent.h"
#include "engine/CUserProfileManager.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CPCMouseLook.h"
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#include "engine/GFAngles.h"
#include "engine/GFLimit.h"

// FableWin Cross delegates to operator^. The retail Update expands both at this site.
static FABLE_FORCEINLINE const C3DVector Cross(const C3DVector& axis, const C3DVector& line) { return axis ^ line; }
namespace NCameraModes {

void CPCMouseLook::Update()
{
    StateLast = StateCurrent;
    C3DVector base = GetObservedThing()->GetPos();
    C3DVector view_pos = GetObservedThing()->GetTCGraphicAppearance()->GetStaticFocalPos();
    const CDefPointer<const CCameraModeDef>& pcam_mode_def = GetCameraModeDef();
    float sphere_rad = pcam_mode_def->DollyLength;
    float phi_couple = pcam_mode_def->PhiRotationCouple;
    float theta_couple = pcam_mode_def->ThetaRotationCouple;
    float cam_sensitivity = CUserProfileManager::Get().GetCameraSensitivity();
    if (cam_sensitivity < 0.0f) cam_sensitivity = 0.0f; else if (cam_sensitivity > 1.0f) cam_sensitivity = 1.0f;
    phi_couple *= cam_sensitivity + 0.5f;
    theta_couple *= cam_sensitivity + 0.5f;
    C2DVector mouse_input(0.0f, 0.0f);
    {
    long num_frames_average = pcam_mode_def->NumberOfFramesToAverageInputsOver;
    if (MouseInputs.size() == (unsigned int)num_frames_average)
        MouseInputs.pop_front();
    C2DVector input = GetRightStickVector();
    if (GetObservedThing()->PeekPlayer().GetCurrentMode() == PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING) {
        if (CUserProfileManager::Get().IsCameraPCBowXYInverted()) input.X *= -1.0f;
        if (CUserProfileManager::Get().IsCameraPCBowYZInverted()) input.Y *= -1.0f;
    } else {
        if (CUserProfileManager::Get().IsCameraXYInverted()) input.X *= -1.0f;
        if (CUserProfileManager::Get().IsCameraYZInverted()) input.Y *= -1.0f;
    }
    MouseInputs.push_back(input);
    for (std::list<C2DVector>::const_iterator it = MouseInputs.begin(); it != MouseInputs.end(); ++it) {
        mouse_input += *it;
    }
    mouse_input /= static_cast<float>(num_frames_average);
    }
    float weight = GetCameraModeDef()->DollyLengthBlendResistance;
    StateCurrent.DollyLength = (weight * StateCurrent.DollyLength + sphere_rad) / (weight + 1.0f);
    StateCurrent.AngleXY += mouse_input.X * phi_couple;
    if (StateCurrent.RecentreTimer >= 0) {
        StateCurrent.AngleXY += StateCurrent.DeltaAngleXY;
        --StateCurrent.RecentreTimer;
    }
    C3DVector line_out = AxisX;
    line_out.Rotate(AxisZ, StateCurrent.AngleXY);
    float up_tangle_limit = GetCameraModeDef()->ThetaAngleLimitUp / 360.0f;
    float down_tangle_limit = GetCameraModeDef()->ThetaAngleLimitDown / 360.0f;
    C3DVector target_view_pos_offset(0.0f, 0.0f, 0.0f);
    if (GetObservedThing()->PeekPlayer().IsZTargeting()) {
        bool selecting_targets = false;
        CGamePlayerInterface* pgp_int = CMainGameComponent::Get()->GetPPlayerInterface();
        if (pgp_int->IsGameActionEventInQueue(GAME_ACTION_TOGGLE_DEACTIVATE_LOCK_TARGET, INPUT_BUTTON_TYPE_HELD, GetObservedThing()->PeekPlayer().GetJoystickDeviceNumber()))
            selecting_targets = true;
        C3DVector line_to_target = GetObservedThing()->GetPhysicsTC()->GetFacingVector();
        const CTCTargetingBase* ptc_targ;
        if (GetObservedThing()->PeekTC(&ptc_targ)) {
            CThing* ptarget = ptc_targ->GetPTargetedThing();
            if (IS_THING_ALIVE(ptarget) && ptarget == ptc_targ->GetPTargetLockedThing()) {
                C3DVector targ_pos;
                ptc_targ->GetTargetedPos(targ_pos, 1.0f);
                line_to_target = targ_pos - GetObservedThing()->GetPos();
                if (!selecting_targets)
                    target_view_pos_offset = (targ_pos - view_pos) * 0.3333f;
            }
        }
        if (!selecting_targets) {
            up_tangle_limit = 0.083333336f;
            down_tangle_limit = 0.22222222f;
            line_to_target.Z = 0.0f;
            if (line_to_target.IsNonZero()) {
                line_to_target.AccurateNormalise();
                C3DVector perp = line_to_target.CrossWithUp();
                float cos_angle = line_out.Dot(line_to_target);
                if (cos_angle < -1.0f) cos_angle = -1.0f; else if (cos_angle > 1.0f) cos_angle = 1.0f;
                float angle = GFArcCos(cos_angle);
                if (line_out.Dot(perp) < 0.0f)
                    angle *= -1.0f;
                const float LIMIT_ANGLE = 0.375f;
                if (fabs(angle) < LIMIT_ANGLE) {
                    line_out = line_to_target;
                    line_out.Rotate(AxisZ, GFGetSign(angle) * LIMIT_ANGLE);
                    float cos_anglexy = AxisX.Dot(line_out);
                    if (cos_anglexy < -1.0f) cos_anglexy = -1.0f; else if (cos_anglexy > 1.0f) cos_anglexy = 1.0f;
                    StateCurrent.AngleXY = GFArcCos(cos_anglexy);
                    if (AxisY.Dot(line_out) < 0.0f)
                        StateCurrent.AngleXY *= -1.0f;
                }
            }
        }
    }
    const float vpo_weight = 3.0f;
    StateCurrent.ViewPosOffset = (StateCurrent.ViewPosOffset * vpo_weight + target_view_pos_offset) / (vpo_weight + 1.0f);
    view_pos += StateCurrent.ViewPosOffset;
    if (CUserProfileManager::Get().IsCameraResetting()) {
        float target_angle_updown = StateCurrent.AngleUpDown;
        C3DVector vel = GetObservedThing()->GetPhysicsTC()->GetPosition() - GetObservedThing()->GetPhysicsTC()->GetLastPosition();
        if (vel.Dot(line_out) < -DELTA_NOTIONAL_ZERO) {
            const float ANGLE_OFFSET = 45.0f;
            target_angle_updown = ANGLE_OFFSET / 360.0f;
        }
        const float BLEND_WEIGHT = 10.0f;
        StateCurrent.AngleUpDown = (StateCurrent.AngleUpDown * BLEND_WEIGHT + target_angle_updown) / (BLEND_WEIGHT + 1.0f);
    }
    const float XY_AFFECT_SCALE = 8.0f;
    StateCurrent.AngleUpDown += mouse_input.Y * theta_couple / ((float)fabs(mouse_input.X) * XY_AFFECT_SCALE + 1.0f);
    if (StateCurrent.AngleUpDown < down_tangle_limit - 0.25f)
        StateCurrent.AngleUpDown = down_tangle_limit - 0.25f;
    else if (StateCurrent.AngleUpDown > 0.25f - up_tangle_limit)
        StateCurrent.AngleUpDown = 0.25f - up_tangle_limit;
    C3DVector line_perp = Cross(AxisZ, line_out);
    line_out.Rotate(line_perp, StateCurrent.AngleUpDown);
    C3DVector new_pos = base + line_out * StateCurrent.DollyLength;
    AddAttractorGoTo(new_pos, 1.0f);
    SetObservedPos(view_pos);
}
}