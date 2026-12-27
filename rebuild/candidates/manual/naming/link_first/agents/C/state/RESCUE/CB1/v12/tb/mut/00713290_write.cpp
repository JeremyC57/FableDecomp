// NTCScriptedControl::CActionTalkBase::GetText() const -- the text of the current message, by value; with the three functions of tc_scripted_control.cpp that use it (0x007132C0, 0x00714F60, 0x00717450)
// Leaf: ?GetText@CActionTalkBase@NTCScriptedControl@@IBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00713290, 32 bytes, `ret 4`. Callee: the copy constructor of CWideString 0x0099B720. Expanded in 0x007132C0 and 0x00714F60, called four times in 0x00717450.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CSUBTITLERENDERER_CLICKPAST
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
// Retail script-resource actor functions.
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISACTIONLISTEMPTY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISLOCKED
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"
#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionStopScripting.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_containers.h"
#include "engine/EAIStateGroupType.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASuspendableProcess.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#include "engine/NTCScriptedControl_CActionWaitForThingToFinishPerformingTasks.h"
#include "engine/NTCScriptedControl_CActionFireProjectileWeapon.h"
#include "engine/NTCScriptedControl_CActionWait.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/NTCScriptedControl_CActionTalkToThing.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"

#include "engine/CPlayerGui.h"
#include "engine/CTCEmoteIcon.h"

inline const long& Max(const long& a, const long& b) { return a < b ? b : a; }
namespace NTCScriptedControl {
class CActionOverheadTalkToThing : public CActionTalkBase {   // Ego_r.pdb and FableWin.pdb: the two flags behind the base
public:
    virtual void Update();                         // 0x00717450
protected:
    virtual void DisplayText();                    // 0x00714F60
private:
    bool ScrollText;                               // +0x90
    bool FinishedScroll;                           // +0x91
};

CWideString CActionTalkBase::GetText() const
{
    const_cast<CActionTalkBase*>(this)->CurrentMessageIndex = 0; return Messages[CurrentMessageIndex].GetText();
}

inline float CActionTalkBase::GetSpeechDurationSeconds() const
{
    return static_cast<float>(GameTurnDuration) / CMainGameComponent::GetConstantFPS();
}
void CActionTalkToThing::DisplayText()
{
    CPlayerGui::Get().GetSubtitleRenderer().Clear(false);
    if (AskingHeroQuestion) {
        if (QuestionButton3 == "") {
            CWideString name(L"");
            CPlayerGui::Get().GetSubtitleRenderer().SetText(GetParentThing().PeekComponent().PeekCutSceneMainFont(),
                GetText(), name, QuestionButton1.ToWideString(), QuestionButton2.ToWideString(), 4, 0.0f, false, true);
        } else {
            CWideString name(L"");
            CPlayerGui::Get().GetSubtitleRenderer().SetText(GetParentThing().PeekComponent().PeekCutSceneMainFont(),
                GetText(), name, QuestionButton1.ToWideString(), QuestionButton2.ToWideString(), QuestionButton3.ToWideString(), 4, 0.0f, false, true);
        }
    } else {
        unsigned long flags = 0x13;
        if (DisplayOverScreenFade) flags = 0x813;
        CWideString text = GetText();
        CPlayerGui::Get().GetSubtitleRenderer().SetText(GetParentThing().PeekComponent().PeekCutSceneMainFont(),
            text, flags, GetSpeechDurationSeconds(), false, true);
        if (!IsSoundPlaying()) CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(false);
    }
}

void CActionOverheadTalkToThing::DisplayText()
{
    ScrollText = GetText().GetLength() >= 25;
    FinishedScroll = false;
    if (ScrollText)
        return;
    CTCEmoteIcon* emote;
    if (!GetParentThing().GetTC(TCI_EMOTEICON, &emote))
        return;
    emote->SetEmoteText(CTCEmoteIcon::EMOTE_PRIORITY_DEBUG_LOW, GetText(), (float)GameTurnDuration / CMainGameComponent::GetConstantFPS(), 0.3f);
}

void CActionOverheadTalkToThing::Update()
{
    CActionTalkBase::Update();
    if (Terminated)
        return;
    if (!ScrollText)
        return;
    if (FinishedScroll)
        return;
    CTCEmoteIcon* emote;
    if (!GetParentThing().GetTC(TCI_EMOTEICON, &emote))
        return;
    long shown;
    {
        long chars = UpdateCounter - GameTurnDuration / 10;
        shown = Max(0L, chars);
    }
    {
        CWideString text;
        bool partial = shown < GetText().GetLength();
        if (partial)
            text.SetAsSubString(GetText().GetAsCharArray() + shown, 24);
        else
            text = GetText();
        bool finished = shown > GetText().GetLength() - 25;
        if (finished)
            FinishedScroll = true;
        emote->SetEmoteText(CTCEmoteIcon::EMOTE_PRIORITY_DEBUG_LOW, text, (float)(GameTurnDuration - UpdateCounter) / CMainGameComponent::GetConstantFPS(), 0.3f);
    }
}
}
