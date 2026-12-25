// NTCScriptedControl::CActionPlayCombatAnimation::CActionPlayCombatAnimation(const CCharString& animation, ...) -- scripted combat animation action
// Leaf: ??0CActionPlayCombatAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1111@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00903590, length 96 bytes (`ret 18h`).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Class table 0x0128D728 (rtti-vtables.tsv). Shape: the expanded CActionBase constructor and PlayedAnim (+0x0c) share one zero register, the
// second argument is stored in UsePhysics (+0x0d), the class table store sinks to just before the string's copy constructor, and the last
// four arguments are stored in declaration order.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_NTCSCRIPTEDCONTROL_CACTIONPLAYCOMBATANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"

namespace NTCScriptedControl {

CActionPlayCombatAnimation::CActionPlayCombatAnimation(const CCharString& animation, bool use_physics, bool add_as_queued_action,
                                                       bool wait_for_animation_to_finish, bool anim_may_need_camera_position_updated,
                                                       bool allow_looking)
    : PlayedAnim(false)
    , UsePhysics(use_physics)
    , Animation(animation)
    , AddAsQueuedAction(add_as_queued_action)
    , WaitForAnimationToFinish(wait_for_animation_to_finish)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(anim_may_need_camera_position_updated)
    , AllowLooking(allow_looking)
{
}

}
