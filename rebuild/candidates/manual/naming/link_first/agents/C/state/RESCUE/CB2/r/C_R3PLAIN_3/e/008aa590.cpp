// public: virtual void __thiscall CGameScriptInterface::AddGossipFactions(class CCharString)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AA590.
// Byte-exact reconstruction of CGameScriptInterface::AddGossipFactions @ 0x008AA590
// Leaf: ?AddGossipFactions@CGameScriptInterface@@UAEXVCCharString@@@Z
//
// Retail is a __fastcall member (this=ecx) taking a CCharString by value. It copies
// the argument into a temporary and forwards it BY VALUE to an inner routine
// (0x8ae660) which takes ownership of that copy; the by-value parameter `name` is then
// destroyed. Modeled here as a __fastcall free function with an edx dummy so the
// CCharString argument stays on the stack (=> ret 4), matching the thiscall layout.

#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// Inner gossip routine @ 0x8ae660: takes the string BY VALUE (owns/destroys the copy).
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPFACTIONS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

void CGameScriptInterface::AddGossipFactions(class CCharString category)
{
    CTCAIScratchpad::AddGossipFactions(category);
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_AddGossipFactions -> CGameScriptInterface::AddGossipFactions, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
