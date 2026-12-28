// CScriptedMapBrush::GetGameArea() const -- the box of world cells that the brush covers
// Leaf: ?GetGameArea@CScriptedMapBrush@@QBEABVC2DBoxI@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E280, 4 bytes, thiscall. No callees.
// Name (two sources): Ego_r.pdb / FableWin.pdb; scripted_map_brush.cpp 65-71. It stands between GetName 0x0082E250 (47-49) and GetGameHeight 0x0082E290 (75-89).
// Callers: CMap::ApplyScriptedMapBrushUpdate 0x008203A0 (twice) and CMap::ApplyScriptedMapBrush 0x00820B80.
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETTERS
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CScriptedMapBrush.h"

const C2DBoxI& CScriptedMapBrush::GetGameArea() const
{
    return *(const C2DBoxI*)((const char*)&GameArea + 4);
}
