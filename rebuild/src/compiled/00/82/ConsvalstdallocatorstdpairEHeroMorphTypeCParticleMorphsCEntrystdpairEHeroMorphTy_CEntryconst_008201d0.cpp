// CMap::SetGroundSizeZAt(const C2DCoordI&, float) -- set the ground height of a cell in the map's height map
// Leaf: ?SetGroundSizeZAt@CMap@@IAEXABVC2DCoordI@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008201D0, 11 bytes: `mov ecx,[ecx+1A7Ch] ; jmp 00825440` (tail call with the same two arguments).
// Caller: CWorldMap::SetGroundSizeZAtBlock 0x0063A910. Callee: CHeightMap::SetSizeZAt 0x00825440. Both PDBs name all three.
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CMAP_SETGROUNDSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/CHeightMap.h"
#include "engine/CMap.h"

void CMap::SetGroundSizeZAt(const C2DCoordI& pos, float size)
{
    HeightMap->SetSizeZAt(pos, size);
}
