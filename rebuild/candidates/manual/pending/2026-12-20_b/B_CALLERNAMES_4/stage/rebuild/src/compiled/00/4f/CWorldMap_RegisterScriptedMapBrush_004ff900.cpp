// CWorldMap::RegisterScriptedMapBrush(long map, const CScriptedMapBrush& brush) -- remember under the brush's name on which map it stands
// Leaf: ?RegisterScriptedMapBrush@CWorldMap@@QAEXJABVCScriptedMapBrush@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FF900, 31 bytes, `ret 8`. Name: Ego_r.pdb 0x004D2EC0; its only caller is CMap::CreateScriptedMapBrush 0x00820F80.
// Callees: CScriptedMapBrush::GetName 0x0082E250, std::map<CCharString, long>::operator[] 0x00519230.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CScriptedMapBrush.h"
#include "engine/CWorldMap.h"
extern template long& std::map<CCharString, long>::operator[](const CCharString&);   // 0x00519230, emitted by its own unit

void CWorldMap::RegisterScriptedMapBrush(long map, const CScriptedMapBrush& brush)
{
    LoadedScriptedMapBrushes[brush.GetName()] = map;
}
