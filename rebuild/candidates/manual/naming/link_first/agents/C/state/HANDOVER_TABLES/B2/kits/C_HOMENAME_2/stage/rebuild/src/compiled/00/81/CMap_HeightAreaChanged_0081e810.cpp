// CMap::HeightAreaChanged(area) -- tells the height map which part of it changed, and keeps the area in the list of up to 20; no area means the whole map
// Leaf: ?HeightAreaChanged@CMap@@QAEXPBVC2DBoxI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081E810, 247 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CHeightMap::AreaChanged 0x008F5FA0, _ftol2 0x00BFEA70 (in the expanded WorldUnitToHeightMapUnit).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ACCESSORS
#define FABLE_RETAIL_PASS31_C2DBOXI_SETTL
#define FABLE_RETAIL_C2DBOXI_SETBR
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CMAP_HEIGHTAREACHANGED
#define FABLE_RETAIL_CMAP_WORLDUNITTOHEIGHTMAPUNIT
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_AREACHANGED
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMap.h"
#include "engine/CHeightMap.h"

void CMap::HeightAreaChanged(const C2DBoxI* area)
{
    C2DBoxI whole;
    if (!area) {
        whole.Initialise(0, 0, WorldSizeX, WorldSizeY);
        area = &whole;
    }
    C2DBoxI changed;
    changed.SetTLX(WorldUnitToHeightMapUnit((float)(0 > area->GetTLX() ? 0 : area->GetTLX())));
    changed.SetTLY(WorldUnitToHeightMapUnit((float)(0 > area->GetTLY() ? 0 : area->GetTLY())));
    changed.SetBRX(WorldUnitToHeightMapUnit((float)(HeightMapSizeX < area->GetBRX() ? HeightMapSizeX : area->GetBRX())));
    changed.SetBRY(WorldUnitToHeightMapUnit((float)(HeightMapSizeY < area->GetBRY() ? HeightMapSizeY : area->GetBRY())));
    HeightMap->AreaChanged(changed);
    if (NoChangedHeightAreas < 20)
        ChangedHeightAreas[NoChangedHeightAreas++] = *area;
}
