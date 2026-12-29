// CTCScriptedControl::SetLocked(CScriptGameResourceObjectScriptedThing&, EScriptAIPriority) -- locks the scripted control onto a thing: the thing goes through a temporary CIntelligentPointer<CScriptGameResourceObjectScriptedThing> into PScriptHandleImp at +0xc, then the locked flag (+0x18) is set and the priority (+0x1c) stored
// Leaf: ?SetLocked@CTCScriptedControl@@QAEXAAVCScriptGameResourceObjectScriptedThing@@W4EScriptAIPriority@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00712C20, length 82 bytes (+14 int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90,
// ~CBaseIntelligentPointer @ 0x00A01C10; the temporary's vtable is this module's CIntelligentPointer<CScriptGameResourceObjectScriptedThing> copy 0x0126552C.
// Caller: CScriptGameResourceObjectScriptedThing @ 0x009039D0. CTCScriptedControl::IsActive (0x004C70F0) reads the same
// byte at +0x18, which confirms the class.
// Class: engine/CTCScriptedControl.h, members as in Ego_r.pdb.
// Shape: the assignment from `&thing` makes a temporary pointer and destroys it; the two stores follow (`mov ecx,[esp+14h]` reads the priority after the destructor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE   // the pointee is only declared here
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_SCRIPTHANDLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
enum EScriptAIPriority;
class CScriptGameResourceObjectScriptedThing;
#include "engine/CIntelligentPointer.h"
#include "engine/CTCScriptedControl.h"

void CTCScriptedControl::SetLocked(CScriptGameResourceObjectScriptedThing& thing, EScriptAIPriority priority)
{
    PScriptHandleImp = &thing;
    Locked = true;
    ScriptAIPriority = priority;
}
