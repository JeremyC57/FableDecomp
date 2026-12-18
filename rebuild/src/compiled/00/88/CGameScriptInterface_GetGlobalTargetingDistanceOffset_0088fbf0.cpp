// Leaf: ?GetGlobalTargetingDistanceOffset@CGameScriptInterface@@UAEMXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_GetGlobalTargetingDistanceOffset@@YIMPAX@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE28 binds ?GlobalTargetingDistanceOffset@CTCAIScratchpad@@2MA (was the descriptive g_GlobalTargetingDistanceOffset): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

float CGameScriptInterface::GetGlobalTargetingDistanceOffset()
{
    return CTCAIScratchpad::GlobalTargetingDistanceOffset;
}