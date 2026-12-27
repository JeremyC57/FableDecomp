// NTCScriptedControl::CActionOverheadTalkToThing::DisplayText() -- decides whether the current line is long enough (25 or more characters) to scroll; a short line goes straight to the emote icon of the creature
// Leaf: ?DisplayText@CActionOverheadTalkToThing@NTCScriptedControl@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00714F60, 195 bytes, `ret`; slot 6 of the class table 0x012659FC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CWideString copy constructor 0x0099B720, GetLength 0x0099B220, destructor 0x0099B510, CVectorMap::LowerBound 0x0040F020 (GetTC expanded),
//   CTCEmoteIcon::SetEmoteText 0x0071AC70. Data: CMainGameComponent::ConstantFPS 0x01375550.
// Both calls of CActionTalkBase::GetText are expanded here (0x00717450 calls it). The scroll test is stored into the member before the temporary dies and read again.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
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
}
