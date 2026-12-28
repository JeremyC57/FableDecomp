// CMap::ApplyAllScriptedMapBrushes() -- queue every scripted map brush of the list, each over its own creation time
// Leaf: ?ApplyAllScriptedMapBrushes@CMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820C90, 44 bytes, no direct caller. Callees: CScriptedMapBrush::GetName 0x0082E250, CMap::ApplyScriptedMapBrush 0x00820B80.
// Name: Ego_r.pdb and FableWin.pdb (map.cpp 159-164): the same walk with GetName and ApplyScriptedMapBrush(name, true). Was landed as CMapBrushApplier_00820c90::ApplyAll.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

void CMap::ApplyAllScriptedMapBrushes()
{
    for (std::list<CScriptedMapBrush>::iterator it = ScriptedMapBrushes.begin(); it != ScriptedMapBrushes.end(); ++it)
        ApplyScriptedMapBrush(ScriptedMapBrushes.begin()->GetName(), true);
}
