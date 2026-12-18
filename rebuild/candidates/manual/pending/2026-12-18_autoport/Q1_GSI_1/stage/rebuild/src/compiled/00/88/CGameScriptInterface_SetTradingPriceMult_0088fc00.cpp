// Naming (kit P2_AIS_2, 2026-12-18): 0x013833D4 binds ?TradingPriceMult@CTCAIScratchpad@@2MA (was the descriptive g_tradingPriceMult): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FC00 / 0x0088FC10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
//
// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?SetTradingPriceMult@CGameScriptInterface@@UAEXM@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/CGameScriptInterface.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
float CTCAIScratchpad::TradingPriceMult;

void CGameScriptInterface::SetTradingPriceMult(float mult)
{
    CTCAIScratchpad::TradingPriceMult = mult;
}
