// Leaf: ?GetTradingPriceMult@CGameScriptInterface@@UAEMXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_GetTradingPriceMult@@YIMPBUCGameScriptInterface@@@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
class CGameScriptInterface;
// Naming (kit P2_AIS_2, 2026-12-18): 0x013833D4 binds ?TradingPriceMult@CTCAIScratchpad@@2MA (was the descriptive g_TradingPriceMult): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FC00 / 0x0088FC10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

float CGameScriptInterface::GetTradingPriceMult()
{
    return CTCAIScratchpad::TradingPriceMult;
}