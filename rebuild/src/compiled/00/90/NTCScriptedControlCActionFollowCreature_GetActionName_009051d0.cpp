// NTCScriptedControl::CActionFollowCreature::GetActionName() const -- the action's name, "CActionFollowCreature"
// Leaf: ?GetActionName@CActionFollowCreature@NTCScriptedControl@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009051D0, 25 bytes, thiscall, `ret 4`.
// Identity: vtable slot 4 of NTCScriptedControl::CActionFollowCreature (the CActionBase::GetActionName slot, Ego_r.pdb); the
//   returned literal at 0x0128D850 is the class's own name.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCScriptedControl.h"
#include "engine/NTCScriptedControl_CActionFollowCreature.h"

CCharString NTCScriptedControl::CActionFollowCreature::GetActionName() const
{
    return CCharString("CActionFollowCreature");
}
