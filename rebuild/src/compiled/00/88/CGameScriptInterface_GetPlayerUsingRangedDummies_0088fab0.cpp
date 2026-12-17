// Leaf: ?GetPlayerUsingRangedDummies@CGameScriptInterface@@UAE_NXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_GetPlayerUsingRangedDummies@@YI_NPAUCGameScriptInterface@@@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingRangedDummies: was extern bool g_playerUsingRangedDummies;
bool CGameScriptInterface::GetPlayerUsingRangedDummies()
{
    return CTCAIScratchpad::PlayerUsingRangedDummies;
}