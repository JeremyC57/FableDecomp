// public: virtual void __thiscall CGameScriptInterface::AddRumourCategory(class CCharString const &) const
// Leaf: ?AddRumourCategory@CGameScriptInterface@@UBEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A9DB0.
#define FABLE_RETAIL_NSCRIPT   // alias route: engine/CGameScriptInterface.h declares AddRumourCategory under this class-model switch
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

void CGameScriptInterface::AddRumourCategory(const CCharString& category) const
{
    CTCAIScratchpad::AddGossip(category);
}