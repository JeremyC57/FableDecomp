#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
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

void CMap::ApplyScriptedMapBrush(const CCharString& name, bool over_time)
{
    CScriptedMapBrush& brush = GetScriptedMapBrush(name);
    brush.GetGameArea();
    float time = brush.GetCreationTime();
    ScriptedMapBrushUpdateAreas.push_back(CScriptedMapBrushUpdateArea(time, brush.GetName()));
    if (!over_time || 1.0f / CMainGameComponent::GetConstantFPS() >= brush.GetCreationTime()) {
        ApplyScriptedMapBrushUpdate(1.0f, brush);
        ScriptedMapBrushUpdateAreas.back().Timer = 0;
    }
}
