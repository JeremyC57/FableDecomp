// NTCScriptedControl::CActionDoCreatureAction::GetActionName() const -- "CActionDoCreatureAction"
// Leaf: ?GetActionName@CActionDoCreatureAction@NTCScriptedControl@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00718DB0, 25 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CCharString::CCharString 0x0099EBF0.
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"

namespace NTCScriptedControl {
CCharString CActionDoCreatureAction::GetActionName() const
{
    return CCharString("CActionDoCreatureAction", -1);
}
}
