// Leaf: ?SetBettingAccept@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1E binds ?BettingAccept@CTCAIScratchpad@@2_NA (was the descriptive g_bettingAccept): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING + FABLE_RETAIL_BETTING_PROCESS_INPUT.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#define FABLE_RETAIL_BETTING_PROCESS_INPUT
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
bool CTCAIScratchpad::BettingAccept;

void CGameScriptInterface::SetBettingAccept(bool accept)
{
    *(unsigned char*)&CTCAIScratchpad::BettingAccept = (unsigned char)accept;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetBettingAccept -> CGameScriptInterface::SetBettingAccept, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
