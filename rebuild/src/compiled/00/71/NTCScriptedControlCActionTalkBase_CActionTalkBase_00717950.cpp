// NTCScriptedControl::CActionTalkBase::CActionTalkBase(CThing& target, bool make_target_listen, bool use_camera_tags, bool sound_in_2d) -- the script thing of the target, all counters and indices at their start; the first call sets up the default camera tags
// Leaf: ??0CActionTalkBase@NTCScriptedControl@@IAE@AAVCThing@@_N11@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717950, 198 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// The flag is FirstTimeInit, a static of this function (Ego_r.pdb, tc_scripted_control.obj). VC7.1 knows that no store through a pointer reaches it, so the row needs
//   no /Oa.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CThing::GetScriptThing 0x004C7E50,
//   NTCScriptedControl::CActionTalkBase::InitialiseDefaultCameraTags 0x007167E0.
// Class table: 0x012659A8.
// Unit: the file also has 0x0071A530, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
inline CScriptThing::~CScriptThing() { }

namespace NTCScriptedControl {
CActionTalkBase::CActionTalkBase(CThing& target, bool make_target_listen, bool use_camera_tags, bool sound_in_2d)
    : PTargetThing(target.GetScriptThing())
    , UpdateCounter(0)
    , TimeCurrentLineStarted(0.0)
    , TimeCurrentLineLasts(0.0)
    , CurrentMessageIndex(0)
    , GameTurnDuration(0)
    , NextAttitudeTagIndex(-1)
    , NextAnimationTagIndex(-1)
    , NextCameraTagIndex(-1)
    , LastActionPriority(-1)
    , FramesUntilNextGesture(-1)
    , LastGestureAnimIndex(-1)
    , CameraToBeMovedDueToMovedSetupPositionsCount(0)
    , PreviousConversationAttitude((EConversationAttitude)1)
    , AddedConversationMode(false)
    , FarEnoughAwayForFacingCamera(false)
    , MakeTargetListen(make_target_listen)
    , UseCameraTags(use_camera_tags)
    , CameraTagsWereUsed(false)
    , LookingAtListener(false)
    , SoundIn2D(sound_in_2d)
    , SoundStartedPlaying(false)
    , ThingLookingPosSet(false)
    , ParentIsDemonDoor(false)
    , GettingUp(false)
    , SkippedCurrentLine(false)
{
    static bool FirstTimeInit = true;
    if (FirstTimeInit) {
        FirstTimeInit = false;
        InitialiseDefaultCameraTags();
    }
}
}
