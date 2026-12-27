// NTCScriptedControl::CActionTalkBase::OnAdd() -- when the target has to listen and is another thing with a scripted control, a new conversation starts and the target gets a CActionTalkedTo
// Leaf: ?OnAdd@CActionTalkBase@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00714D30, 205 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseObject::CBaseObject 0x0099A380, CTCScriptedControl::AddAction 0x007137D0.
// Class table: 0x01265520.
// Unit: the file also has 0x00718840, 0x00717E60, as in Fable.exe.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
#include "engine/NTCScriptedControl_CActionTalkedTo.h"

namespace NTCScriptedControl {
void CActionTalkBase::OnAdd()
{
    if (!MakeTargetListen)
        return;
    CThing& parent = GetParentThing();
    if (PTargetThing.GetPThing() == &parent)
        return;
    CTCScriptedControl* control;
    if (!PTargetThing.GetPThing()->GetTC(TCI_SCRIPTED_CONTROL, &control))
        return;
    Conversation.Reset(new CScriptConversation);
    control->AddAction(new CActionTalkedTo(GetParentThing(), *Conversation.Get()));
}
}
