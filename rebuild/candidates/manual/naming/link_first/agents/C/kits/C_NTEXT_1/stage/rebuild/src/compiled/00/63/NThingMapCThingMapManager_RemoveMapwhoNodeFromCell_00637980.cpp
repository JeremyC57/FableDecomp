// NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node) -- takes a node out of the list of its cell
// Leaf: ?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@IAEXAAVCThingMapCell@2@AAVCMapwhoNode@2@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00637980, 72 bytes.
// The body does not read `this`.
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL
#include "engine/CThingMapManager.h"

namespace NThingMap {

void CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node)
{
    if (node.PNext != 0)
        node.PNext->PPrevious = node.PPrevious;
    if (node.PPrevious != 0)
        node.PPrevious->PNext = node.PNext;
    else if (cell.PFirstNode == &node)
        cell.PFirstNode = node.PNext;
    node.PPrevious = 0;
    node.PNext = 0;
    node.PCell = 0;
}

}
