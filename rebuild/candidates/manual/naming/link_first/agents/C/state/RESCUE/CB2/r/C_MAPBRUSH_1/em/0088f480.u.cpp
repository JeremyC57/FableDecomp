// CGameScriptInterface::ApplyScriptBrush(const CCharString& name) const -- have the world map apply the named scripted map brush over the brush's own creation time
// Leaf: ?ApplyScriptBrush@CGameScriptInterface@@UBEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088F480, 32 bytes. Callees: CWorld::GetWorldMap (slot 12 of CWorld's table), CWorldMap::ApplyScriptedMapBrush 0x004FE510.
//   FableWin.exe has the same two calls (game_script_interface_actions.cpp 10691-10694).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void CGameScriptInterface::ApplyScriptBrush(const CCharString& name) const
{
    World->GetWorldMap(); World->GetWorldMap().ApplyScriptedMapBrush(name, true);
}
