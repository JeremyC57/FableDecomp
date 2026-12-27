// NTCScriptedControl::CActionTalkedTo::Update() -- ends the action when the talker is dead or the conversation is gone; the talker looks its thing up again first, unless it is null
// Leaf: ?Update@CActionTalkedTo@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00713240, 65 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50.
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
void CActionTalkedTo::Update()
{
    if (!Talker.IsNull())
        Talker.UpdateThingAttachment();
    if (Talker.IsDead() || !Conversation.GetPItem())
        Terminated = true;
}
}
