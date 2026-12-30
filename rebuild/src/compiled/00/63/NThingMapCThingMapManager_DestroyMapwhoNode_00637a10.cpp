// NThingMap::CThingMapManager::RemoveThing(CTCMapwho& mapwho) -- takes the four corner nodes of a thing that is not local out of their cells
// Leaf: ?RemoveThing@CThingMapManager@NThingMap@@QAEXAAVCTCMapwho@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00637A10, 108 bytes.
// Callees: CThing::IsLocal 0x004C7E30, RemoveMapwhoNodeFromCell 0x00637980.
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_PASS22_SHARED_NODE
#define FABLE_RETAIL_CTCMAPWHO_SETINMAP
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CThingMapManager.h"
#include "engine/CTCMapwho.h"

namespace NThingMap {

void CThingMapManager::RemoveThing(CTCMapwho& mapwho)
{
    if (mapwho.ParentThing->IsLocal())
        return;
    if (mapwho.GetTLNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetTLNode().PCell, mapwho.GetTLNode());
    if (mapwho.GetTRNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetTRNode().PCell, mapwho.GetTRNode());
    if (mapwho.GetBRNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetBRNode().PCell, mapwho.GetBRNode());
    if (mapwho.GetBLNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetBLNode().PCell, mapwho.GetBLNode());
    mapwho.SetInMap(false);
    --NoThings;
}

}
