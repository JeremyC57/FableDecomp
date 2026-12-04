#define FABLE_RETAIL_TARGETED_WALK_HEROCOMBAT_HANDLE
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
// Leaf: ?UpdateTargetedPositionRandomWalk@CTCTargetingPlayer@@IAEXXZ
#define FABLE_RETAIL_GFARCTAN_CUTSCENE_PASS30
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CHEROCOMBATDEF_RANGED
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#include "fable_string.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CCamera.h"
#include "engine/CGameCameraManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CTCTargetingPlayer.h"

#include "engine/GFFloatRandom.h"
#include "engine/GFAngles.h"

void CTCTargetingPlayer::UpdateTargetedPositionRandomWalk()
{
    CTCHeroRangedAttacks* ptc_ranged;
    if (GetParentThing().GetTC(&ptc_ranged)) {
        float build_up = ptc_ranged->GetPullBackAmount();
        float accuracy = ptc_ranged->GetShotAccuracyFraction();
        float offset_scale = build_up;
        float offset_scale_second_order = build_up;
        const CGameCameraManager* pcam_man;
        GetWorld().GetGameCamera()->GetCameraManager(&pcam_man);
        C3DVector line_to_target_pos = TargetedPos - pcam_man->GetCamera().PeekWorldPos();
        float dist_to_target = line_to_target_pos.GetAccurateMagnitude();
        if (dist_to_target < DELTA_NOTIONAL_ZERO)
            return;
        {
            line_to_target_pos /= dist_to_target;
            float main_radius = dist_to_target * (1.0f / 7.0f);
            float second_order_radius = main_radius * 0.1f;
            const CTCHeroExperience* ptc_exp;
            if ((GetParentThing().GetTypeFlags() & 8) && GetParentThing().PeekTC(&ptc_exp)) {
                CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), static_cast<CThingCreatureBase*>(0));
                if (!creature.GetPHeroCombatDef().IsNull()) {
                    const CHeroCombatDef& hero_combat_def = *creature.GetPHeroCombatDef();
                    float weight = hero_combat_def.RangedAccuracyShakeyCursorWeighting.GetParameter(*ptc_exp);
                    offset_scale_second_order *= ((hero_combat_def.RangedAccuracyShakeyCursor.HighValue - hero_combat_def.RangedAccuracyShakeyCursor.LowValue) * weight
                                    + hero_combat_def.RangedAccuracyShakeyCursor.LowValue);
                    second_order_radius = main_radius * hero_combat_def.RangedAccuracyShakeFractionOfRadius;
                }
            }
            C3DVector x_axis(0.0f, 0.0f, 0.0f);
            if (fabs(line_to_target_pos.X) > fabs(line_to_target_pos.Y)) {
                x_axis.Y = 1.0f;
                x_axis.X = line_to_target_pos.Y / line_to_target_pos.X * -1.0f;
            } else {
                x_axis.X = 1.0f;
                x_axis.Y = line_to_target_pos.X / line_to_target_pos.Y * -1.0f;
            }
            x_axis.AccurateNormalise();
            C3DVector y_axis = x_axis ^ line_to_target_pos;
            y_axis.AccurateNormalise();
            float random_walk_mag = 0.0f;
            // The original code disables the first-order random walk here.
            bool need_new_desired_pos = false;
            if (need_new_desired_pos &&
                    DeltaTargetedPosOffset.GetSquaredMagnitude() >=
                    (TargetedPosOffset - DesiredTargetedPosOffset).GetSquaredMagnitude()) {
                float rad_outer = 1.0f;
                float rad_inner = rad_outer / 3.0;
                C3DVector line(-TargetedPosOffset.X, -TargetedPosOffset.Y, 0.0f);
                float offset_size = line.GetAccurateMagnitude();
                float size = offset_size < DELTA_NOTIONAL_ZERO ? 0.0f : offset_size / main_radius;
                float tan_angle = rad_inner / rad_outer;
                float max_angle = GFArcTan(tan_angle);
                if (max_angle < 0.0) max_angle = 0.0f;
                else if (max_angle > 0.5) max_angle = 0.5f;
                float angle_use = GFFloatRandom(max_angle, GetWorld().GetWorldSeed());
                float rad_use = GFFloatRandom(rad_outer - rad_inner, GetWorld().GetWorldSeed()) + (size + rad_inner);
                if (!line.IsNonZero()) line = C3DVector(1.0f, 0.0f, 0.0f);
                line.AccurateNormalise();
                line.Rotate(C3DVector(0.0f, 0.0f, 1.0f), angle_use);
                line *= rad_use;
                DesiredTargetedPosOffset = TargetedPosOffset + line.ToC2DVector();
                DeltaTargetedPosOffset = (DesiredTargetedPosOffset - TargetedPosOffset) * 0.01f;
            }
            float angle = GFFloatRandom(1.0f, GetWorld().GetWorldSeed());
            float shake_radius = GFFloatRandom(second_order_radius, GetWorld().GetWorldSeed());
            TargetedPosOffsetSecondOrder = C2DVector(((float)GFSin(angle)), ((float)GFCos(angle)));
            TargetedPosOffset += DeltaTargetedPosOffset;
            TargetedPosOffset3D = (x_axis * TargetedPosOffset.X + y_axis * TargetedPosOffset.Y) * main_radius * offset_scale * random_walk_mag;
            // The comma expression discards the X-axis product in both original binaries.
            TargetedPosOffset3D += (x_axis * TargetedPosOffsetSecondOrder.X, y_axis * TargetedPosOffsetSecondOrder.Y) * shake_radius * offset_scale_second_order;
        }
    }
}