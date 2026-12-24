// Leaf: ?SetHUDEnabled@CGameScriptInterface@@UBEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPLAYERGUI_FORCECLOSE_DECL
#define FABLE_RETAIL_CPLAYERGUI_FORCEOPEN_DECL
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerGui.h"
struct CHud;
extern CHud* g_hud;



void CGameScriptInterface::SetHUDEnabled(bool enabled) const
{
    if (enabled)
        ((CPlayerGui*)g_hud)->ForceOpen();
    else
        ((CPlayerGui*)g_hud)->ForceClose();
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetHUDEnabled -> CGameScriptInterface::SetHUDEnabled, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
