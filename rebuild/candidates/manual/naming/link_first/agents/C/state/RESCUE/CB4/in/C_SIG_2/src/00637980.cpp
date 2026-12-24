// NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CMapwhoCell* cell, CMapwhoNode* node) -- unlinks a node from its cell's doubly linked list (fixing the cell head) and clears the node's links and cell
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00637980, length 72 bytes.
// No callees. A __fastcall member that never reads `this` (`ret 8`, ecx overwritten at once).
// Node layout: +0x04 next, +0x08 prev, +0x0c owning cell; the cell's first word is its head.
// Shape: null compared against a hoisted zero register (edx, also the value of the three clears);
// the clears (prev, next, cell -- in that order) are tail-duplicated into both arms of the
// `prev` test.
#define FABLE_RETAIL_MAP_VALIDATE
class CTCMapwho;
#include "engine/C2DCoordI.h"
#include "engine/C2DExtentsI.h"
#include "engine/NThingMap_CThingMap.h"       // NThingMap::CThingMapCell, CMapwhoNode

namespace NThingMap {
class CThingMapManager {
protected:
    void RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node);
};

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
