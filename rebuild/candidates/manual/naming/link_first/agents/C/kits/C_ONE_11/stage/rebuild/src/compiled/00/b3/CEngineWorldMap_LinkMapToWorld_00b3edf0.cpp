// Leaf: ?LinkMapToWorld@CEngineWorldMap@@AAEXPAVCEngineMap@@J@Z
// CEngineWorldMap::LinkMapToWorld(CEngineMap* map, long mapIndex) -- stamp the map's index into every world-grid cell (32-unit cells) its world rectangle covers
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3EDF0, 131 bytes (+ int3 padding).
// Callees: none.
// Layout: `this` is engine/CEngineWorldMap.h (Map +0x0c as short*, MapArrayWidth +0x10, MapOffsetX +0x18, MapOffsetY +0x1c --
//   the retail offsets equal the PDB's this low). CEngineMap is modelled locally: its retail MapWidth / MapHeight / WorldPosX /
//   WorldPosY (unsigned short) sit at +0x5c/+0x5e/+0x60/+0x62, 4 below the PDB (the retail STLport list iterator before them
//   is narrower), so engine/CEngineMap.h does not fit.
// Shape: the four cell bounds are signed shifts (`sar 5`) of long differences of zero-extended words; the row index is
//   spilled to the dead argument slot across the inner loop, the row base `MapArrayWidth * y` is re-multiplied for every
//   cell (both members re-read after each store through `short*`).
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_LINKMAPS_ONE
#define FABLE_RETAIL_CENGINEMAP
#define FABLE_RETAIL_CENGINEMAP_PEEK
#include "engine/CEngineWorldMap.h"
#include "engine/CEngineMap.h"

void CEngineWorldMap::LinkMapToWorld(CEngineMap* map, long index)
{
    long startX = (map->PeekWorldX() - MapOffsetX) >> 5;
    long startY = (map->PeekWorldY() - MapOffsetY) >> 5;
    long endX = (map->PeekWorldX() + map->PeekWidth() - MapOffsetX) >> 5;
    long endY = (map->PeekWorldY() + map->PeekHeight() - MapOffsetY) >> 5;
    for (long y = startY; y < endY; ++y)
        for (long x = startX; x < endX; ++x)
            Map[MapArrayWidth * y + x] = index;
}
