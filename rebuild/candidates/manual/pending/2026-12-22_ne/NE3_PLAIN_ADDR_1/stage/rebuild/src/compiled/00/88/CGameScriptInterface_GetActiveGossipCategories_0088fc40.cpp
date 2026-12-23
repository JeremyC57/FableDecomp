// CGameScriptInterface::GetActiveGossipCategories() -- the static map CTCAIScratchpad::ActiveGossipCategories
// Leaf: ?GetActiveGossipCategories@CGameScriptInterface@@UAEABV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088FC40, 6 bytes: mov eax, offset ActiveGossipCategories ; ret. No direct caller: slot 885 of the CGameScriptInterface vtable 0x01260F0C.
// Name: Ego_r.pdb + FableWin.pdb ?GetActiveGossipCategories@CGameScriptInterface@@UAEABV?$map@...XZ (engine/CGameScriptInterface.h slot 885); the slot behind it holds the overload that takes a name.
//   Was the free stand-in CGameScriptInterface_GetActiveGossipCategories, which returned the address as a number.
// Data: CTCAIScratchpad::ActiveGossipCategories 0x013BAE2C (Ego_d.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_BOOL_MAPS
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

const std::map<CCharString, bool>& CGameScriptInterface::GetActiveGossipCategories()
{
    return CTCAIScratchpad::ActiveGossipCategories;
}
