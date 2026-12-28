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
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETTERS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"
#include "engine/CMainGameComponent.h"

void CMap::UpdateScriptedMapBrushes()
{
    if (!ScriptedMapBrushUpdateAreas.empty()) {
        for (std::vector<CScriptedMapBrushUpdateArea>::iterator it = ScriptedMapBrushUpdateAreas.begin(); it != ScriptedMapBrushUpdateAreas.end(); ) {
            CScriptedMapBrush& brush = GetScriptedMapBrush(it->Name);
            it->Timer -= 1.0f / CMainGameComponent::GetConstantFPS();
            if (it->Timer < 0.0f) {
                it = ScriptedMapBrushUpdateAreas.erase(it);
            } else {
                ApplyScriptedMapBrushUpdate((brush.GetCreationTime() - it->Timer) / brush.GetCreationTime(), brush);
                ++it;
            }
        }
    }
}
