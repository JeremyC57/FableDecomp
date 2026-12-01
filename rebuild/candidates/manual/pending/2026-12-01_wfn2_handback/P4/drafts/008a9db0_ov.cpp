// Leaf: ?AddRumourCategory@CGameScriptInterface@@UBEXABVCCharString@@@Z
// Header-lane probe (WN2D): the callee 0x008AE660 is ?AddGossip@CTCAIScratchpad@@SIXVCCharString@@@Z (Ego_r + FableWin, the one-string
//   static overload); engine/CTCAIScratchpad.h declares only the two-string overload, so this draft needs that declaration.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP_CATEGORY
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::AddRumourCategory(const CCharString& category) const
{
    CTCAIScratchpad::AddGossip(category);
}
