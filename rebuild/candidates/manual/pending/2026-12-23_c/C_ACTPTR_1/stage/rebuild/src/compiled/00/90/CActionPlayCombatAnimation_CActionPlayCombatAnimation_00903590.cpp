// NTCScriptedControl::CActionPlayCombatAnimation::CActionPlayCombatAnimation(animation, use_physics, add_as_queued_action, ...) -- a scripted action that plays a combat animation: the arguments, not played yet
// Leaf: ??0CActionPlayCombatAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1111@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00903590, 82 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CCharString::CCharString 0x0099EC30.
// Class table: 0x0128D728.
// Unit: the file also has 0x009050A0, as in Fable.exe.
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
