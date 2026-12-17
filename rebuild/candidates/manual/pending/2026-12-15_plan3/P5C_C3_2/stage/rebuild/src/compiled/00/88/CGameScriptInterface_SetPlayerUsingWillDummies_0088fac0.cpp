// Leaf: ?SetPlayerUsingWillDummies@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingWillDummies: was extern unsigned char g_playerUsingWillDummies;

void CGameScriptInterface::SetPlayerUsingWillDummies(bool bUsing)
{
    CTCAIScratchpad::PlayerUsingWillDummies = bUsing;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetPlayerUsingWillDummies -> CGameScriptInterface::SetPlayerUsingWillDummies, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
