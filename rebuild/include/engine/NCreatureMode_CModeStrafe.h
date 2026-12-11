#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESTRAFE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESTRAFE_H
#ifdef FABLE_RETAIL_NCREATUREMODE_STRAFING_NAME_PASS32
// The two GetStrafingAnimationName overloads share the original creature_mode_strafe TU.
// The thing overload needs a visible vector overload to retain its read-only argument effects.
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"
namespace NCreatureMode {
#ifdef FABLE_RETAIL_NCREATUREMODE_STRAFING_NAME_VISIBLE_COPY_PASS32
inline
#endif
CCharString FABLE_FASTCALL GetStrafingAnimationName(const C3DVector& velocity, const C3DVector& facing_dir, EMovementType)
{
    const float MIN_RECOGNISABLE_SPEED = 0.005f;
    C3DVector norm_vel(velocity);
    C3DVector norm_facing(facing_dir);
    norm_vel.Z = norm_facing.Z = 0.0f;
    float speed = velocity.GetAccurateMagnitude();
    if (speed > DELTA_NOTIONAL_ZERO)
        norm_vel /= speed;
    if (norm_facing.IsNonZero())
        norm_facing.AccurateNormalise();
    C3DVector perpendicular = norm_vel.Cross(norm_facing);
    float cos_theta = norm_vel.Dot(norm_facing);
    CCharString anim_name("STRAFE_IDLE", -1);
    if (speed > MIN_RECOGNISABLE_SPEED) {
        if (fabs(cos_theta) > 1.0f / GFRoot(2.0f))
            anim_name = cos_theta < 0.0f ? "STRAFE_MOVEMENT_BACK" : "STRAFE_MOVEMENT_FORWARD";
        else
            anim_name = perpendicular.Z < 0.0f ? "STRAFE_MOVEMENT_LEFT" : "STRAFE_MOVEMENT_RIGHT";
    }
    return anim_name;
}
}
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CCountedPointer.h"
#include "engine/NAnimationEntryBodge_CAnimEntryLite.h"
#include "engine/EMovementType.h"
class CAnimateThing;
class CThingCreatureBase;
namespace NCreatureMode {
CCharString FABLE_FASTCALL GetStrafingAnimationName(const CThing& thing, EMovementType move_type);
bool FABLE_FASTCALL GetAnimDistanceAndIndexFromAnimName(const CThingCreatureBase& creature, const CCharString& name, long& index, float& distance);
class CModeStrafe : public CTCCreatureModeManager::CModeBase {
public:
    virtual void AnimUpdate(CAnimateThing& anim);
#ifdef FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_ONACTIVATE
    // NF128 opt-in (q6454 / q6394 / q6395, row 0x008E9A30): Ego_r.pdb 0x0090FFC0 / FableWin.pdb 0x02AD8350
    // ?OnActivate@CModeStrafe@NCreatureMode@@UAEXXZ (slot 5 of the CModeStrafe vtable 0x01268588) and its own slot-3 FrameUpdate
    // override (0x008EA220 in that vtable). Declarations only: no layout change.
    virtual void FrameUpdate();                                  // slot 3, 0x008EA220
    virtual void OnActivate();                                   // slot 5, 0x008E9A30
#endif
private:
#ifdef FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
    // FableWin 02AD86D0, expanded in retail AnimUpdate at 008E9BC0.
    void SetUpStrafingAnimation(const CCharString& anim_name);
#endif
    bool GetBestFrameInAimingAnim(float& frame) const;   // 0x008E9460
    float         AnimMovementDistance;                  // +0x1c
    CCharString   StrafeAnimName;                        // +0x20
    long          AnimIndex;                             // +0x24
    bool          LastUsable;                            // +0x28
    CAnimFilterOfGroup Filter;                           // +0x2c CAnimFilterOfGroup
    long          ActiveWeapon;                          // +0x38
    long          AimingNumFrames;                       // +0x3c
    long          AimingCenterFrame;                     // +0x40
    float         RumbleParam;                           // +0x44
    float         PullBackAmount;                        // +0x48
    bool          ForceAnimNoBlendIn;                    // +0x4c
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectileAim;        // +0x50
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectileBuildUp;    // +0x58
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectilePullBack;   // +0x60
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimStrafeUpperBody;      // +0x68
};

FABLE_STATIC_ASSERT_AT(36, sizeof(CModeStrafe) == 0x70);
}
#endif
#endif
