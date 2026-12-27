#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKBASE_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKBASE_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CSubtitledMessage.h"
namespace NTCScriptedControl {
class CScriptConversation;
class CActionTalkBase : public CTCScriptedControl::CActionBase {
public:
    virtual void Update();
    virtual void OnActivate();
    virtual void OnAdd();
    virtual void OnCleanup();
protected:
    CActionTalkBase(CThing&, bool, bool, bool);
    CWideString GetText() const;                                         // 0x00713290
    float GetSpeechDurationSeconds() const;
    bool IsSoundPlaying() const { return SoundStartedPlaying; }
    virtual void DisplayText() = 0;
#ifdef FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
    // Opt-in (row 0x0121EC80): the private static of Ego_d.pdb (0x013BAD18). No layout change.
private:
    static std::vector<CSubtitledMessage::CCameraTag> DefaultCameraTags;
protected:
#endif
#ifdef FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
private:
    static void FABLE_FASTCALL InitialiseDefaultCameraTags();                           // 0x007167E0
protected:
#endif
    CScriptThing PTargetThing;
    long UpdateCounter;
    double TimeCurrentLineStarted;
    double TimeCurrentLineLasts;
    CArray<CSubtitledMessage> Messages;
    long CurrentMessageIndex;
    CCountedPointer<CScriptConversation> Conversation;
    long GameTurnDuration;
    long NextAttitudeTagIndex;
    long NextAnimationTagIndex;
    long NextCameraTagIndex;
    long LastActionPriority;
    long FramesUntilNextGesture;
    long LastGestureAnimIndex;
    long CameraToBeMovedDueToMovedSetupPositionsCount;
    EConversationAttitude PreviousConversationAttitude;
    bool AddedConversationMode;
    bool FarEnoughAwayForFacingCamera;
    bool MakeTargetListen;
    bool UseCameraTags;
    bool CameraTagsWereUsed;
    bool LookingAtListener;
    bool SoundIn2D;
    bool SoundStartedPlaying;
    C3DVector ThingLookingFromPos;
    C3DVector ThingLookingAtPos;
    bool ThingLookingPosSet;
    bool ParentIsDemonDoor;
    bool GettingUp;
    bool SkippedCurrentLine;
};
}
FABLE_STATIC_ASSERT_AT(60, sizeof(NTCScriptedControl::CActionTalkBase) == 0x90);
#endif
