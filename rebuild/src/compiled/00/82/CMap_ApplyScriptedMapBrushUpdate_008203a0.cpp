// CMap::ApplyScriptedMapBrushUpdate(float interpolate, const CScriptedMapBrush& brush) -- lay a scripted map brush over the height map: in part (heights only, weighted by the distance from the
//   middle) while interpolate is below 1, else wholly, with themes, blends and things; then tell the world map which area changed
// Leaf: ?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z
// Flags: /d2inlT80
// Inline-budget: /d2inlT80 -- Fable.exe expands SetEngineThemeAtIncludingExtraCells at its one call here and calls it from CMap::CopyPos (0x0081F2F1). Eight plain spellings of the two bodies
//   leave the call; 80 is the smallest value that expands it (79 does not).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008203A0, 997 bytes.
// Callees: CScriptedMapBrush::GetGameArea 0x0082E280, GetGameHeight 0x0082E290, GetTheme 0x0082E330, GetThemeBlend 0x0082E3D0, CMap::AddThemeDefIndexToPalette 0x008F70F0,
//   CWorldMap::ConvertLocalMapAreaToWorldArea 0x004FC560; by the class tables ScriptedMapBrushAddThings, ScriptedMapBrushMoveThings, ScriptedMapBrushRemoveThings (slots 10, 12, 11),
//   CWorld::PeekWorldMap and GetWorldMap, CWorldMap::GetMapNumberAt and HeightAreaChanged.
// One file for two rows: FableWin.pdb has SetEngineThemeAtIncludingExtraCells in map.cpp too (lines 1677-1688, this function 221-283).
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
#define FABLE_RETAIL_CMAP_ENGINEACCESSORS
#define FABLE_RETAIL_CHEIGHTMAPCELL_ACCESSORS
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT_INLINE
#define FABLE_RETAIL_CWORLDMAP_LOCALAREATOWORLDAREA
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_C2DVECTOR
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"
#include "engine/C2DVector.h"

void CMap::ApplyScriptedMapBrushUpdate(float interpolate, const CScriptedMapBrush& brush)
{
    C2DBoxI area = brush.GetGameArea();
    ++area.TLX;
    ++area.TLY;
    long centre_x = area.BRX - (area.BRX - area.TLX) / 2;
    long centre_y = area.BRY - (area.BRY - area.TLY) / 2;
    float oo_max_distance = 1.0f / C2DVector((float)(centre_x - area.BRX), (float)(centre_y - area.BRY)).GetMagnitude();
    if (fabsf(interpolate - 1.0f) > 1e-4f) {
        for (long y = area.TLY; y < area.BRY; ++y) {
            for (long x = area.TLX; x < area.BRX; ++x) {
                float distance = C2DVector((float)(x - centre_x), (float)(y - centre_y)).GetMagnitude() * oo_max_distance;
                float point_interpolate = 1.0f - distance;
                point_interpolate = point_interpolate * point_interpolate;
                float new_interpolate = point_interpolate * interpolate;
                double interpolate_3 = pow((double)interpolate, 3.0);
                double interpolate_4 = pow((double)interpolate, 4.0);
                new_interpolate = new_interpolate * (float)interpolate_3 + (float)interpolate_4;
                if (new_interpolate > 1.0f)
                    new_interpolate = 1.0f;
                float old_height = HeightMap->GetCell(C2DCoordI(x, y)).Height;
                float new_height = brush.GetGameHeight(x, y) * new_interpolate + (1.0f - new_interpolate) * old_height;
                HeightMap->SetSizeZAt(C2DCoordI(x, y), new_height);
            }
        }
    } else {
        for (long y = area.TLY; y < area.BRY; ++y) {
            for (long x = area.TLX; x < area.BRX; ++x) {
                float new_height = brush.GetGameHeight(x, y);
                HeightMap->SetSizeZAt(C2DCoordI(x, y), new_height);
                for (long c1 = 0; c1 < 3; ++c1)
                    SetEngineThemeAtIncludingExtraCells(x, y, brush.GetTheme(x, y, c1), c1);
                for (long c1 = 0; c1 < 2; ++c1)
                    SetEngineBlendAtIncludingExtraCells(x, y, brush.GetThemeBlend(x, y, c1), c1);
            }
        }
        ScriptedMapBrushAddThings(brush);
        ScriptedMapBrushMoveThings(brush);
        ScriptedMapBrushRemoveThings(brush);
    }
    long map_number = World.PeekWorldMap().GetMapNumberAt(WorldPos);
    C2DBoxI global_space_area = World.PeekWorldMap().ConvertLocalMapAreaToWorldArea(map_number, brush.GetGameArea());
    World.GetWorldMap().HeightAreaChanged(&global_space_area);
}

void CMap::SetEngineThemeAtIncludingExtraCells(long x, long y, unsigned long theme_def_index, unsigned long index)   // 0x0081EF30, a row of its own on this file
{
    if (theme_def_index > 0) {
        unsigned long theme_palette_index = AddThemeDefIndexToPalette(theme_def_index);
        HeightMap->GetCell(C2DCoordI(x, y)).EngineThemePaletteIndex[index] = (unsigned char)theme_palette_index;
    } else
        HeightMap->GetCell(C2DCoordI(x, y)).EngineThemePaletteIndex[index] = 0;
}
