// Leaf: ?SetBoastingEnabled@CGameScriptInterface@@UAEX_N@Z

#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
// Naming (kit P2_AIS_2, 2026-12-18): 0x013833D8 binds ?BoastingEnabled@CTCAIScratchpad@@2_NA (was the descriptive g_boastingEnabled): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FC20 / 0x0088FC30 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

void CGameScriptInterface::SetBoastingEnabled(bool enabled)
{
*(unsigned char*)&CTCAIScratchpad::BoastingEnabled = (unsigned char)enabled;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetBoastingEnabled -> CGameScriptInterface::SetBoastingEnabled, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
