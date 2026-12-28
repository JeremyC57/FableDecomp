// CMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time) -- queue a scripted map brush as an update area; without use_script_time, or when its creation time fits in one frame, apply it fully now
// Leaf: ?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820B80, 194 bytes.
// Callees: CMap::GetScriptedMapBrush(name) 0x0081E960, CScriptedMapBrush::GetGameArea 0x0082E280 (result not used) and GetName 0x0082E250, the copy constructor 0x0099EC30 and the
//   destructor 0x0099EAE0 of CCharString, vector::_M_insert_overflow of the update areas 0x00826450, CMap::ApplyScriptedMapBrushUpdate 0x008203A0.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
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

void CMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time)
{
    CScriptedMapBrush& brush = GetScriptedMapBrush(name);
    brush.GetGameArea();
    ScriptedMapBrushUpdateAreas.push_back(CScriptedMapBrushUpdateArea(brush.GetCreationTime(), brush.GetName()));
    if (!use_script_time || 1.0f / CMainGameComponent::GetConstantFPS() >= brush.GetCreationTime()) {
        ApplyScriptedMapBrushUpdate(1.0f, brush);
        ScriptedMapBrushUpdateAreas.front().Timer = 0;
    }
}
