// NCreatureMode::CModeStrafe::GetBestFrameInAimingAnim(float& frame) -- aim direction (camera forward when the player is first-person
//   targeting or locked on, else focus->target when the target is valid, else the driver's forward) -> acos of its normalised Z
//   as a fraction of a turn, clamped to [1/90, 151/360], mapped onto the aiming animation's frame range as a 0..1 fraction;
//   returns false when the direction is degenerate
// Leaf: ?GetBestFrameInAimingAnim@CModeStrafe@NCreatureMode@@ABE_NAAM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E9460, 683 bytes (`ret 4`).
// Callees: CTCGraphicAppearance::GetDummyObject 0x004C08C0 ("WEAPON_FOCUS_01" 0x0126515C), CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   CVectorMap::LowerBound const 0x004365B0 (inline GetTC 8, unchecked miss path), CTCPhysicsBase::GetFacingVector (slot 70, +0x118),
//   CTCTargetingBase::GetPTargetedThing (slot 33, +0x84) / GetTargetedPos (slot 37, +0x94), IsValidRangedWeaponTargetForShooter 0x0085F8D0
//   (__fastcall, 45 degrees), CThing::GetPlayer 0x004C7A30, CPlayer::IsFirstPersonTargeting 0x004874D0, CAIGameCameraBase::GetCameraManager
//   (slot 10, +0x28) of the current game camera, _CIacos 0x00BFEBA2.
// Data: 1e-4 0x0129BA3C, 1.0 0x0122DED8, -1.0 0x0122DEE0, 1/(2pi) 0x01237F08, 1/90 0x0125D1E4, 151/360 0x01287CC0,
//   1/(151/360 - 1/90) 0x01287CBC, 0.0 0x0122DEDC.
// Naming (NF481 gen): 0x0085F8D0 ?IsValidRangedWeaponTargetForShooter@NCreatureMode@@YI_NABVCThing@@0M@Z (was ?IsValidRangedWeaponTargetForShooter@@YI_NPAVCThing@@0M@Z, FREE)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETINGAI
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISPCPROJECTILEAIMING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CCamera.h"
#include "engine/CGameCameraManager.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode_CModeStrafe.h"
#include <math.h>
#pragma intrinsic(sqrt, acos)

namespace NCreatureMode {
bool __fastcall IsValidRangedWeaponTargetForShooter(const CThing& target, const CThing& shooter, float max_angle);   // 0x0085F8D0

bool CModeStrafe::GetBestFrameInAimingAnim(float& frame) const
{
    C3DVector focus;
    CRightHandedSet axes;
    ParentThing.GetTCGraphicAppearance()->GetDummyObject("WEAPON_FOCUS_01", 0, 0, focus, axes, 1.0f);
    const CThing& parent = ParentThing;
    const CTCTargetingBase* targeting;
    parent.PeekTC(TCI_TARGETING, &targeting);
    C3DVector direction = parent.GetPhysicsTC()->GetFacingVector();
    bool valid_target = false;
    if (IS_THING_ALIVE(targeting->GetPTargetedThing())
        && IsValidRangedWeaponTargetForShooter(ParentThing, *targeting->GetPTargetedThing(), 45.0f))
        valid_target = true;
    if (ParentThing.GetPlayer().IsFirstPersonTargeting() || ParentThing.GetPlayer().IsPCProjectileWeaponThirdPersonAimingMode()) {
        const CGameCameraManager* camera_manager;
        CMainGameComponent::Get()->PeekWorld().PeekGameCamera()->GetCameraManager(&camera_manager);
        direction = camera_manager->GetCamera().PeekViewDirection();
    } else {
        C3DVector target_pos;
        if (targeting->GetTargetedPos(target_pos, 1.0f) && valid_target)
            direction = target_pos - focus;
    }
    float squared_length = direction.GetSquaredMagnitude();
    if (squared_length > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        float cos_angle = direction.Z * (1.0f / (float)sqrt(squared_length));
        if (cos_angle < -1.0f)
            cos_angle = -1.0f;
        else if (cos_angle > 1.0f)
            cos_angle = 1.0f;
        float angle = (float)acos(cos_angle) * 0.15915493667125702f;
        float num_frames = (float)AimingNumFrames;
        if (angle < 0.011111111f)
            angle = 0.011111111f;
        else if (angle > 0.41944444f)
            angle = 0.41944444f;
        float result = (num_frames - 1.0f) * (angle - 0.011111111f) * 2.4489796f / (float)AimingNumFrames;
        if (result < 0.0f)
            result = 0.0f;
        else if (result > 1.0f)
            result = 1.0f;
        frame = result;
        return true;
    }
    return false;
}
}
