// NTCScriptedControl::CActionOverheadTalkToThing::CActionOverheadTalkToThing(CThing& target, const char* text_name, ETextGroupSelectionMethod selection_method) -- a talk action over the head: the messages of the text
// Leaf: ??0CActionOverheadTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBDW4ETextGroupSelectionMethod@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717BC0, 143 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CSubtitledMessage::GetMessagesFromTextName 0x004CEBB0, CSubtitledMessage::~CSubtitledMessage 0x004D1DB0, free 0x00BFEA14.
// Class table: 0x012659FC.
// Unit: the file also has 0x0071A5A0, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCBASE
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
#include "engine/NTCScriptedControl_CScriptConversation.h"
#include "engine/NTCScriptedControl_CActionOverheadTalkToThing.h"
inline CScriptThing::~CScriptThing() { }

namespace NTCScriptedControl {
CActionOverheadTalkToThing::CActionOverheadTalkToThing(CThing& target, const char* text_name, ETextGroupSelectionMethod selection_method)
    : CActionTalkBase(target, false, false, false)
    , ScrollText(false)
    , FinishedScroll(false)
{
    CArray<CSubtitledMessage> messages;
    CSubtitledMessage::GetMessagesFromTextName(messages, text_name, 0, selection_method);
    Messages = messages;
}
}
