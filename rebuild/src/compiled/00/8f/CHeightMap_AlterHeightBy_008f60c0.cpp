// CHeightMap::AlterHeightBy(long, long, float) -- clamp and update an in-range height cell
// Leaf: ?AlterHeightBy@CHeightMap@@AAEXJJM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F60C0, 165 bytes. Callee: CHeightMap::SetSizeZAt 0x00825440. Private in both PDBs.
// Model: the shared engine/CHeightMap.h.
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_C2DBOXI
#include "engine/CHeightMap.h"
template<class T> inline const T& HeightMin(const T&a,const T&b){return a<b?a:b;}
template<class T> inline const T& HeightMax(const T&a,const T&b){return a<b?b:a;}

void CHeightMap::AlterHeightBy(long x, long y, float delta)
{
    if (x >= 0 && y >= 0 && x < SizeX && y < SizeY) {
        float height = Cells[(SizeY - y) * (SizeX + 1) + x].Height + delta;
        SetSizeZAt(C2DCoordI(x, y), HeightMax(0.0f, HeightMin(2047.0f, height)));
    }
}
