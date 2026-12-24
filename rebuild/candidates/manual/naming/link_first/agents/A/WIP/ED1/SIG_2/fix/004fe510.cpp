// CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool apply) -- look the brush up in the name-to-map-number map and forward it to that map
// Leaf: ?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FE510, length 54 bytes (+ int3 padding), `ret 8`. Name: Ego_r.pdb and FableWin.pdb.
// Callees: map<CCharString, long>::_M_find @ 0x0042B467, CMap::ApplyScriptedMapBrush(const CCharString&, bool) @ 0x00820B80 on the entry's map pointer.
// Shape: the map is at +0x14 (`lea edi,[esi+14h]`), its header is compared with the result; the node's value (+0x14) indexes Maps (+0x20, 0x48 bytes
// each: `lea edx,[eax+eax*8]` then `[eax+edx*8+10h]`, the map pointer at +0x10). The neighbour 0x004FE550 is the overload with const CScriptedMapBrush&.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CWorldMap.h"
#include "engine/CMapInfo.h"
#include "engine/CMap.h"

void CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool apply)
{
    std::map<CCharString, long>::iterator it = LoadedScriptedMapBrushes.find(name);
    if (it != LoadedScriptedMapBrushes.end())
        Maps[it->second].PMap->ApplyScriptedMapBrush(name, apply);
}
