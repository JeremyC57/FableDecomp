// Leaf: ?SetCheapHeadLooking@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1B binds ?CheapHeadLooking@CTCAIScratchpad@@2_NA (was the descriptive g_cheapHeadLooking): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
bool CTCAIScratchpad::CheapHeadLooking;
void CGameScriptInterface::SetCheapHeadLooking(bool val)
{
    *(unsigned char*)&CTCAIScratchpad::CheapHeadLooking = (unsigned char)val;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetCheapHeadLooking -> CGameScriptInterface::SetCheapHeadLooking, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
