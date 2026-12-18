// Leaf: ?SetQuitTavernGame@CGameScriptInterface@@UAEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// Naming (kit P2_AIS_2, 2026-12-18): 0x013BAE1C binds ?QuitTavernGame@CTCAIScratchpad@@2_NA (was the descriptive g_quitTavernGame): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FB00 / 0x0088FB10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

void CGameScriptInterface::SetQuitTavernGame(bool quit)
{
    *(unsigned char*)&CTCAIScratchpad::QuitTavernGame = (unsigned char)quit;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetQuitTavernGame -> CGameScriptInterface::SetQuitTavernGame, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
