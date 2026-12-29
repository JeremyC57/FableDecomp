// public: virtual void __thiscall CGameScriptInterface::AddGossipFactions(class CCharString)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AA590.
// Byte-exact reconstruction of CGameScriptInterface::AddGossipFactions @ 0x008AA590
// Leaf: ?AddGossipFactions@CGameScriptInterface@@UAEXVCCharString@@@Z
//
// The argument is taken by value. A copy of it (CCharString copy constructor 0x0099EC30) goes by value to CTCAIScratchpad::AddGossipFactions 0x008AEAC0,
// which destroys that copy; then the function destroys its own argument (0x0099EAE0). `ret 4`.

#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// CTCAIScratchpad::AddGossipFactions 0x008AEAC0, static, takes the string by value.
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
