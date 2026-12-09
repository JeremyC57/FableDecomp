// Leaf: ?SetCountBetMoneyDown@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"                     // static bool CountBetMoneyDown 0x013BAE24 (?CountBetMoneyDown@CTCAIScratchpad@@2_NA, both PDBs)

void CGameScriptInterface::SetCountBetMoneyDown(bool count)
{
    CTCAIScratchpad::CountBetMoneyDown = count;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetCountBetMoneyDown -> CGameScriptInterface::SetCountBetMoneyDown, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
