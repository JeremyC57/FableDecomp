// CMap::ScriptedMapBrushRemoveThings(const CScriptedMapBrush&) -- kills every living thing the brush lists as deleted
// Leaf: ?ScriptedMapBrushRemoveThings@CMap@@MAEXABVCScriptedMapBrush@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008209C0, 193 bytes, slot 11 of the class table of CMap.
// Callees: CScriptedMapBrush::GetThingsToDelete 0x0082E910, CWorld::PeekWorldMap (slot 13), CWorldMap::GetMapNumberAt(const C2DCoordI&) (slot 17), CWorld::GetThingManager (slot 3),
//   CThingManager::GetPThingWithUID 0x0051ED80, CThing::Kill 0x004C9B80.
// Classes: engine/CMap.h, engine/CWorld.h, engine/CWorldMap.h, engine/CThing.h, engine/CThingManager.h, engine/CScriptedMapBrush.h and the shared list.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGLISTS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CScriptedMapBrush.h"

void CMap::ScriptedMapBrushRemoveThings(const CScriptedMapBrush& brush)
{
    std::list<unsigned __int64> things;
    brush.GetThingsToDelete(things);
    World.PeekWorldMap().GetMapNumberAt(WorldPos);
    for (std::list<unsigned __int64>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* thing = World.GetThingManager().GetPThingWithUID(*it);
        if (thing && !thing->IsDead())
            thing->Kill(false);
    }
}
