// NTCScriptedControl::CActionTalkBase::SetUpTextAndSpeech() -- start the current conversation line: reset the line's tag cursors, remember the speaker / listener pair (a new pair resets the conversation camera), play the line's speech (or random lip movement for a silent line), time the line from the speech duration in game turns, pick the next gesture delay, take the first attitude tag, arm the animation tags, and pick the line's camera (its own tags, else a default camera tag), then let the action update
// Leaf: ?SetUpTextAndSpeech@CActionTalkBase@NTCScriptedControl@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00716B30, 681 bytes (+7 int3 to 0x00716DE0), thiscall, `ret`; ebp frame (the inline-asm ceiling).
// Retail-asm: 0x00716CA5 `fistp dword ptr [ebp-4]` and 0x00716D02 `fistp dword ptr [ebp-4]` -- the engine's inline-assembly
//   GFFloatToLongCeil (engine/GFFloatToLongCeil.h: `fld ; fadd half ; fistp ; fild ; fsub one ; fstp ; cmp ; jne ; dec`) expanded twice.
// Shape: the speech-duration / gesture-delay products are double (`fild ConstantFPS ; fmul st(1)`): the line length is the double
//   member, the gesture delay a double local; the narrator is passed through the inline GetNarrator() (Ego_r.pdb
//   ?GetNarrator@CActionTalkBase@NTCScriptedControl@@IBEABVCCharString@@XZ), which makes VC7.1 form the message address before the
//   SpeechIndex load (0x00716C3B `add eax,ecx`; a message reference / pointer alone folds it into `[eax+ebx+4]`).
// Identity: Ego_r.pdb ?SetUpTextAndSpeech@CActionTalkBase@NTCScriptedControl@@AAEXXZ (donor 0x0072AFB0, 720 bytes, before Update
//   0x0072B280 = retail 0x00716DE0); private, no stack arguments.
// Callees: CScriptThing slots 75 IsAlive / 11 GetPThing (the target), CVectorMap LowerBound 0x0040F020 (GetTC<CTCTalk>, TCI_TALK 15),
//   CTCTalk::PlaySpeech(CASoundBank&, long, bool, const CCharString&, EDialogueLayer, bool, bool) 0x006E3580, the silent-line call
//   0x006E2A50 (landed as CTCTalk::SetUpSpeechSample), GFGetTime 0x009E1BC0, CTCTalk::GetCurrentSpeechDuration 0x006E2840,
//   GFFloatRandom 0x004978A0 (seed CMainGameComponent +0x1613C), CTCBase::GetWorld 0x00686A70, the current game camera's slot 9
//   GetCameraManager, CGameCameraManager::IsUsingScriptedCameraMode 0x00697AE0, GetNextCameraTagIndex 0x00712E40,
//   SetUpCamera 0x00715A70, the action's slot 6 (Update tail).
// Data: LastParentUID 0x013BAD08, LastTargetUID 0x013BAD10 (both in Ego_r.pdb, FableWin.pdb and Ego_d.pdb), DefaultCameraTagIndex 0x01380C34, CameraLine
//   0x013BAD00, DefaultCameraTags 0x013BAD18, ConstantFPS 0x01375550, 0.5-turn constant 0x0122F59C (the speech-duration pad).
// Classes: engine/NTCScriptedControl_CActionTalkBase.h, engine/CSubtitledMessage.h, engine/CTCTalk.h (FABLE_RETAIL_CTCTALK_CONVERSATION).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCBASE_TALKACTION_FRIEND
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDMODE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_TAG_ACCESSORS
#define FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX
#define FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
#define FABLE_RETAIL_CACTIONTALKBASE_SPEECH_CAMERA
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CTCTalk.h"
#include "engine/CTCScriptedControl.h"
#include "engine/CMainGameComponent.h"
#include "engine/CVectorMap.h"
#include "engine/CArray.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFGetTime.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#include "engine/NSpeechGainManager.h"

inline CGameCameraManager& NTCScriptedControl::CActionTalkBase::GetCameraManager() const
{
    CGameCameraManager* manager;
    PTCScript->GetWorld().GetGameCamera()->GetCameraManager(&manager);
    return *manager;
}

void NTCScriptedControl::CActionTalkBase::SetUpTextAndSpeech()
{
    NextAttitudeTagIndex = -1;
    NextAnimationTagIndex = -1;
    NextCameraTagIndex = -1;
    SoundStartedPlaying = false;
    SkippedCurrentLine = false;
    unsigned __int64 speaker = GetParentThing().GetUniqueID();
    unsigned __int64 listener = 0;
    if (PTargetThing.IsAlive())
        listener = PTargetThing.GetPThing()->GetUniqueID();
    if (!((LastParentUID == speaker || LastParentUID == listener)
          && (LastTargetUID == speaker || LastTargetUID == listener))) {
        DefaultCameraTagIndex = -1;
        CameraLine = CAMERA_LINE_NONE;
    }
    LastParentUID = speaker;
    LastTargetUID = listener;
    CTCTalk* talk;
    if (GetParentThing().GetTC(&talk)) {
        const CSubtitledMessage& message = Messages[CurrentMessageIndex];
        if (message.GetSpeechIndex() > 0) {
            talk->PlaySpeech(*message.GetPSpeechBank(), message.GetSpeechIndex(), false, GetNarrator(),
                             NSpeechGainManager::DIALOGUE_LAYER_FOREGROUND, SoundIn2D, true);
        } else {
            talk->PlayRandomLipMovement();
            SoundStartedPlaying = true;
            TimeCurrentLineStarted = GFGetTime();
        }
        TimeCurrentLineLasts = talk->GetCurrentSpeechDuration() + 0.5f;
        GameTurnDuration = GFFloatToLongCeil((float)(CMainGameComponent::GetConstantFPS() * TimeCurrentLineLasts));
        UpdateCounter = 0;
        double gesture_delay = GFFloatRandom(1.7f, CMainGameComponent::Get()->GetWorldSeed()) + 0.5f;
        FramesUntilNextGesture = GFFloatToLongCeil((float)(CMainGameComponent::GetConstantFPS() * gesture_delay));
        if (!Messages[CurrentMessageIndex].GetAttitudeTags().empty())
            talk->SetAttitude(Messages[CurrentMessageIndex].GetAttitudeTags().begin()->second);
        if (!Messages[CurrentMessageIndex].GetAnimationTags().empty()) {
            NextAnimationTagIndex = 0;
            FramesUntilNextGesture = -1;
        }
        if (UseCameraTags) {
            if (!Messages[CurrentMessageIndex].GetCameraTags().empty()) {
                NextCameraTagIndex = 0;
            } else {
                if (!GetCameraManager().IsUsingScriptedCameraMode())
                    CameraTagsWereUsed = true;
                long index = GetNextCameraTagIndex(DefaultCameraTagIndex);
                if (index != DefaultCameraTagIndex) {
                    DefaultCameraTagIndex = index;
                    SetUpCamera(DefaultCameraTags[index]);
                }
            }
        }
    }
    DisplayText();
}
