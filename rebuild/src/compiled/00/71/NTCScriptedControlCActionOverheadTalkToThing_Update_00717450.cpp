// NTCScriptedControl::CActionOverheadTalkToThing::Update() -- the talk update of the base, then, while a long line scrolls: the next 24 characters of it (or its end) in the emote icon of the creature
// Leaf: ?Update@CActionOverheadTalkToThing@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717450, 380 bytes, `ret`; slot 1 of the class table 0x012659FC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CActionTalkBase::Update 0x00716DE0, CActionTalkBase::GetText 0x00713290 (called four times; this file holds the copy that is its row), CVectorMap::LowerBound 0x0040F020
//   (GetTC expanded), CWideString 0x0099AED0 0x0099B510 0x0099B220 0x0099AF10 0x0099B770 0x0099B7D0, CTCEmoteIcon::SetEmoteText 0x0071AC70. Data: CMainGameComponent::ConstantFPS 0x01375550.
// Shape: the count of the characters shown is a signed division by 10 and an inline maximum that returns a reference, in a block of its own; the text local and the rest are
//   in a second block, so they use the same two words of the frame.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCEmoteIcon.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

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
