// Leaf: ?SetGlobalTargetingDistanceOffset@CGameScriptInterface@@UAEXM@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE28 binds ?GlobalTargetingDistanceOffset@CTCAIScratchpad@@2MA (was the descriptive g_globalTargetingDistanceOffset): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
float CTCAIScratchpad::GlobalTargetingDistanceOffset;

void CGameScriptInterface::SetGlobalTargetingDistanceOffset(float offset)
{
    CTCAIScratchpad::GlobalTargetingDistanceOffset = offset;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetGlobalTargetingDistanceOffset -> CGameScriptInterface::SetGlobalTargetingDistanceOffset, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
