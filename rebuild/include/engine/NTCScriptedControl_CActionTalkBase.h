#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKBASE_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKBASE_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CSubtitledMessage.h"
#ifdef FABLE_RETAIL_CACTIONTALKBASE_SPEECH_CAMERA
class CGameCameraManager;
#endif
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
#ifdef FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS
    // Opt-in (row 0x0088E500): FableWin.pdb 0x02A8AA80 ?SetGlobalUseCameraTags@CActionTalkBase@NTCScriptedControl@@SIX_N@Z, public
    // static, inline in retail; the private static flag (Ego_d.pdb) is at 0x01380C30. No layout change.
public:
    static void FABLE_FASTCALL SetGlobalUseCameraTags(bool use) { GlobalUseCameraTags = use; }
private:
    static bool GlobalUseCameraTags;                                    // 0x01380C30
protected:
#endif
#ifdef FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX
    // Opt-in (account C, row 0x0089B110 CGameScriptInterface::StartMovieSequence): ?ResetLastCameraTagIndex@CActionTalkBase@NTCScriptedControl@@SIXXZ is a
    // function symbol of FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb); expanded at 0x0089B1EF. The two private statics are data symbols of all three:
    // ?DefaultCameraTagIndex@CActionTalkBase@NTCScriptedControl@@0JA and ?CameraLine@CActionTalkBase@NTCScriptedControl@@0W4ECameraLine@12@A. The first is -1
    // in the image and indexes DefaultCameraTags (0x00716DAA..0x00716DC0); 0x00712EB0 tells the three values of the second apart. No layout change.
public:
    static void __fastcall ResetLastCameraTagIndex() { DefaultCameraTagIndex = -1; CameraLine = CAMERA_LINE_NONE; }
private:
    enum ECameraLine { CAMERA_LINE_NONE, CAMERA_LINE_LEFT, CAMERA_LINE_RIGHT };
    static long DefaultCameraTagIndex;                                   // 0x01380C34
    static ECameraLine CameraLine;                                       // 0x013BAD00
protected:
#endif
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
#ifdef FABLE_RETAIL_CACTIONTALKBASE_SPEECH_CAMERA
    // Opt-in (rows 0x00712E40, 0x00716B30, 0x00716DE0), off by default. Functions: Ego_r.pdb and FableWin.pdb; the two statics: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
    // GetNarrator and GetCameraManager have no copy in Fable.exe (expanded in 0x00716B30). No layout change.
    const CCharString& GetNarrator() const { return Messages[CurrentMessageIndex].GetNarrator(); }
    long GetNextCameraTagIndex(long current_index);                      // 0x00712E40
private:
    CGameCameraManager& GetCameraManager() const;
    bool IsCameraToBeSetupDueToMovedSetupPositions(const CSubtitledMessage::CCameraTag& tag) const;   // 0x00713010
    void SetUpCamera(const CSubtitledMessage::CCameraTag& tag);          // 0x00715A70
    void SetUpTextAndSpeech();                                           // 0x00716B30
    static unsigned __int64 LastParentUID;                               // 0x013BAD08
    static unsigned __int64 LastTargetUID;                               // 0x013BAD10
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
