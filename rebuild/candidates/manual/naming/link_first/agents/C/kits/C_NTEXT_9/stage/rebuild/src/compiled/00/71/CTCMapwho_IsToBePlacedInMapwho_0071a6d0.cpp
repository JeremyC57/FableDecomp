// CTCMapwho::IsToBePlacedInMapwho(const C3DVector& pos) const -- a thing belongs in the mapwho when its position is inside the world map, or when its place touches a thing map
// Leaf: ?IsToBePlacedInMapwho@CTCMapwho@@QBE_NABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071A6D0, length 61 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CTCBase::PeekWorldMap 0x00686D20 (called twice), CWorldMap::IsPosInMap 0x004FC600, NThingMap::CThingMapManager::IsToBePlacedInMapwho 0x00637F40 (the
//   manager at world map +0x10).
// Shape: the manager is taken into a local before the arguments of the second call are pushed; `if (!f()) return false; return true;` gives `test al,al ; setne al`.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_THINGMAPMANAGER
#include "engine/CWorldMap.h"
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "engine/CThingMapManager.h"
#define FABLE_RETAIL_CTCMAPWHO
#include "engine/CTCMapwho.h"

bool CTCMapwho::IsToBePlacedInMapwho(const C3DVector& pos) const
{
    if (PeekWorldMap().IsPosInMap(pos))
        return true;
    const NThingMap::CThingMapManager& manager = PeekWorldMap().GetThingMapManager();
    if (!manager.IsToBePlacedInMapwho(*this, pos))
        return false;
    return true;
}
