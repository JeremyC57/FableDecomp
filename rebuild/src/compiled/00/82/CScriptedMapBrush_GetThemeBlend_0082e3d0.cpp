// CScriptedMapBrush::GetThemeBlend(long x, long y, unsigned long layer) const -- the theme blend of one layer of the brush cell at game-map (x, y);
//   0 outside the brush game area.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E3D0, 78 bytes, thiscall `ret 0Ch`; Ego_r.pdb / FableWin.pdb ?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z
//   (caller 0x008203A0 binds it). No callees.
// Shape: the bounds test is the inline C2DBoxI::ContainsPoint (FableWin 01C82100 body, opt-in FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31)
//   on a C2DCoordI temporary, the row width the inline C2DBoxI::GetWidth (FABLE_RETAIL_C2DBOXI_GETWIDTH): retail compares against memory,
//   re-reads TLY for the subtraction and copies TLX (`mov esi,edi ; sub eax,esi`). Cells is the STLport vector<CScriptedMapCell> (opt-in
//   FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS: Ego_r.pdb nested CScriptedMapCell, 20 bytes, ThemeBlend at +0x10).
// Leaf: ?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

unsigned char CScriptedMapBrush::GetThemeBlend(long x, long y, unsigned long layer) const
{
    if (GameArea.ContainsPoint(C2DCoordI(x, y)))
        return Cells[(y - GameArea.TLY) * GameArea.GetWidth() - GameArea.TLX + x].ThemeBlend[layer];
    return 0;
}
