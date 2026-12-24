// Leaf: ?ApplyScriptBrush@CGameScriptInterface@@UBEXABVCCharString@@@Z
// CGameScriptInterface::ApplyScriptBrush(const CCharString& name) const -- apply the named script brush through the world map (CWorld slot 12, 0x004FE510 with the name and true)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088F480, length 32 bytes.
// Callees: CWorld virtual slot 12 (+0x30) GetWorldMap, CWorldMap::ApplyScriptedMapBrush(const CCharString&, bool) @ 0x004FE510 (Ego_r.pdb and FableWin.pdb). Shape: the arguments
// pushed before the virtual call, `ret 4`.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void CGameScriptInterface::ApplyScriptBrush(const CCharString& name) const
{
    World->GetWorldMap().ApplyScriptedMapBrush(name, true);
}
