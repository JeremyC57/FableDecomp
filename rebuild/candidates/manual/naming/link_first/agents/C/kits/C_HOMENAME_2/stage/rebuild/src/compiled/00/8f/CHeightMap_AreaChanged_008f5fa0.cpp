// CHeightMap::AreaChanged(area) -- keeps a valid area in the list of up to 30 and marks each of its cells as changed
// Leaf: ?AreaChanged@CHeightMap@@AAEXABVC2DBoxI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F5FA0, 165 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ACCESSORS
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_CHEIGHTMAP_AREACHANGED
#include "stlport/fable_containers.h"
#include "engine/C2DBoxI.h"
#include "engine/CHeightMap.h"

void CHeightMap::AreaChanged(const C2DBoxI& area)
{
    if (area.TLX >= area.BRX || area.TLY >= area.BRY || NoMapUpdateAreas >= 30)
        return;
    MapUpdateAreas[NoMapUpdateAreas] = area;
    ++NoMapUpdateAreas;
    for (long y = area.TLY; y < area.BRY; ++y) {
        CHeightMapCell* cell = &GetCell(C2DCoordI(area.TLX, y));
        for (long x = area.TLX; x < area.BRX; ++x, ++cell)
            cell->Changed = true;
    }
}
