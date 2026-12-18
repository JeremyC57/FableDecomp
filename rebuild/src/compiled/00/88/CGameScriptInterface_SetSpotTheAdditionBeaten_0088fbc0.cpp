// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?SetSpotTheAdditionBeaten@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/CGameScriptInterface.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
bool CTCAIScratchpad::SpotTheAdditionBeaten;

void CGameScriptInterface::SetSpotTheAdditionBeaten(bool beaten)
{
    CTCAIScratchpad::SpotTheAdditionBeaten = beaten;
}
