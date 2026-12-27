// Leaf: ?SetHUDEnabled@CGameScriptInterface@@UBEX_N@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPLAYERGUI_FORCECLOSE_DECL
#define FABLE_RETAIL_CPLAYERGUI_FORCEOPEN_DECL
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // 0x013B8790 = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (Ego_r.pdb, FableWin.pdb)



void CGameScriptInterface::SetHUDEnabled(bool enabled) const
{
    if (enabled)
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().ForceOpen();
    else
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().ForceClose();
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_SetHUDEnabled -> CGameScriptInterface::SetHUDEnabled, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
