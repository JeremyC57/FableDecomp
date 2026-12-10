// CScriptedMapBrush::SetThemeBlend(long x, long y, unsigned char blend, unsigned long layer) -- store the theme blend of one layer of the
//   brush cell at game-map (x, y); ignored outside the brush game area.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E420, 76 bytes, thiscall `ret 10h`; Ego_r.pdb / FableWin.pdb ?SetThemeBlend@CScriptedMapBrush@@QAEXJJEK@Z
//   (called out of line by CMap::LoadBrushesFromFile 0x00821010). No callees.
// Shape: as the sibling GetThemeBlend 0x0082E3D0: inline C2DBoxI::ContainsPoint on a C2DCoordI temporary and C2DBoxI::GetWidth, Cells the
//   STLport vector<CScriptedMapCell> (opt-in FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS).
// Leaf: ?SetThemeBlend@CScriptedMapBrush@@QAEXJJEK@Z
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

void CScriptedMapBrush::SetThemeBlend(long x, long y, unsigned char blend, unsigned long layer)
{
    if (GameArea.ContainsPoint(C2DCoordI(x, y)))
        Cells[(y - GameArea.TLY) * GameArea.GetWidth() - GameArea.TLX + x].ThemeBlend[layer] = blend;
}
