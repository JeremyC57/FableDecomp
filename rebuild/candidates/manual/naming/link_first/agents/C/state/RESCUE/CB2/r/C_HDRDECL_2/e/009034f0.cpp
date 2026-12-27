// NTCScriptedControl::CActionPlayAnimation::CActionPlayAnimation(const CCharString& animation, ...) -- the scripted "play animation" action
// Leaf: ??0CActionPlayAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1J1J11111@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009034F0, length 117 bytes (`ret 2Ch`).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Class table 0x0128D6F4 (rtti-vtables.tsv). Shape: the expanded CActionBase constructor zeroes PTCScript (+0x04), Activated (+0x08) and
// Terminated (+0x09), PlayedAnim (+0x0c) is zeroed with them before the class table store, the string is copy-constructed after it, then the ten
// scalar arguments are stored in member order. The argument order differs from the member order: UsePhysics (+0x1d) is the 8th scalar argument.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_NTCSCRIPTEDCONTROL_CACTIONPLAYANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"

namespace NTCScriptedControl {

CActionPlayAnimation::CActionPlayAnimation(const CCharString& animation, bool stay_on_last_frame, bool looping, long num_loops,
                                           bool use_movement, long priority, bool add_as_queued_action, bool wait_for_animation_to_finish,
                                           bool use_physics, bool anim_may_need_camera_position_updated, bool allow_looking)
    : PlayedAnim(false)
    , Animation(animation)
    , StayOnLastFrame(stay_on_last_frame)
    , Looping(looping)
    , NumLoops(num_loops)
    , UseMovement(use_movement)
    , UsePhysics(use_physics)
    , Priority(priority)
    , AddAsQueuedAction(add_as_queued_action)
    , WaitForAnimationToFinish(wait_for_animation_to_finish)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(anim_may_need_camera_position_updated)
    , AllowLooking(allow_looking)
{
}

}
