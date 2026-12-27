// NTCScriptedControl::CActionTalkedTo::CActionTalkedTo(CThing& talker, CScriptConversation& conversation) -- a scripted action: a pointer to the conversation and the script thing of the talker
// Leaf: ??0CActionTalkedTo@NTCScriptedControl@@QAE@AAVCThing@@AAVCScriptConversation@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00712DF0, 74 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem
//   0x00A01B90, CThing::GetScriptThing 0x004C7E50.
// Class tables: 0x0126580C, 0x01265804.
// Unit: the file also has 0x007190C0, 0x00711FD0, 0x007185B0, as in Fable.exe.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkedTo.h"

namespace NTCScriptedControl {
CActionTalkedTo::CActionTalkedTo(CThing& talker, CScriptConversation& conversation)
    : Conversation(&conversation)
    , Talker(talker.GetScriptThing())
{
}
}
