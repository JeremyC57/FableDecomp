// Leaf: ?CGameScriptInterface_SetTradingPriceMult@@YGXH@Z
// Naming (kit P2_AIS_2, 2026-12-18): 0x013833D4 binds ?TradingPriceMult@CTCAIScratchpad@@2MA (was the descriptive g_tradingPriceMult): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FC00 / 0x0088FC10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
float CTCAIScratchpad::TradingPriceMult;

void __stdcall CGameScriptInterface_SetTradingPriceMult(int mult)
{
    *(int*)&CTCAIScratchpad::TradingPriceMult = mult;
}