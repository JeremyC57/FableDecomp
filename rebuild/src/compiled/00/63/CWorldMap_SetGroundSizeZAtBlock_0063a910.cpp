// CWorldMap::SetGroundSizeZAtBlock(const C2DCoordI&, float) -- set the ground height of a world block on a changeable map
// Leaf: ?SetGroundSizeZAtBlock@CWorldMap@@QAEXABVC2DCoordI@@M@Z
// Retail: Fable.exe @ 0x0063A910, 96 bytes, `ret 8`. PDB ?SetGroundSizeZAtBlock@CWorldMap@@QAEXABVC2DCoordI@@M@Z
// Callees: CWorldMap::IsPosInMap(const C2DCoordI&) const 0x004FC5B0, primary virtuals (vtable 0x01244AEC) slot 17
// GetMapNumberAt(const C2DCoordI&) 0x004FC080 (+0x44), slot 25 IsPosChangeable(const C2DCoordI&) 0x004FB2F0 (+0x64),
// slot 18 GetMap(long) 0x0051CE20 (+0x48); CWorldMap::ConvertWorldMapCoordsToLocalCoords(long, const C2DCoordI&) const
// 0x004FC3C0 (out of line: this TU is not CWorldMap.cpp), CMap::SetGroundSizeZAt(const C2DCoordI&, float) 0x008201D0
// (PDB ?SetGroundSizeZAt@CMap@@IAEXABVC2DCoordI@@M@Z; manifest label "_Cons_val<...>" is a propagation).
// Shape: the local block is a named frame C2DCoordI filled through the hidden result before the setter's arguments
// are pushed; the float is forwarded as a dword and the map object is fetched last (`GetMap(map).Set(local, size)`).
// Model: the shared engine/CWorldMap.h and engine/CMap.h, as the landed neighbour 0x0063A540.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LINEOFSIGHT
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_CWORLDMAP_FINDMAXZINCELL
#define FABLE_RETAIL_CWORLDMAP_SETGROUNDSIZEZATBLOCK
#define FABLE_RETAIL_CMAP_SETGROUNDSIZEZAT
#define FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/CMap.h"
#include "engine/CWorldMap.h"

void CWorldMap::SetGroundSizeZAtBlock(const C2DCoordI& pos, float size)
{
    if (IsPosInMap(pos))
    {
        long map = GetMapNumberAt(pos);
        if (map && IsPosChangeable(pos))
        {
            C2DCoordI local = ConvertWorldMapCoordsToLocalCoords(map, pos);
            GetMap(map).SetGroundSizeZAt(local, size);
        }
    }
}