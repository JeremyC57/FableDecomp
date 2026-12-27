// NTCScriptedControl::CActionPlayAnimation::CActionPlayAnimation(animation, stay_on_last_frame, looping, num_loops, use_movement, priority, ...) -- a scripted action that plays an animation: the arguments, not played yet
// Leaf: ??0CActionPlayAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1J1J11111@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009034F0, 117 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CCharString::CCharString 0x0099EC30.
// Class table: 0x0128D6F4.
// Unit: the file also has 0x00905070, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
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
