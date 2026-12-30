// CMap::ScriptedMapBrushAddThings(const CScriptedMapBrush&) -- activates every thing the brush lists as added
// Leaf: ?ScriptedMapBrushAddThings@CMap@@MAEXABVCScriptedMapBrush@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820790, 161 bytes, slot 10 of the class table of CMap.
// Callees: CScriptedMapBrush::GetThingsToAdd 0x0082E9C0, CWorld::GetThingManager (slot 3), CThingManager::GetPThingWithUID 0x0051ED80, CThing::SetAsActivated 0x004C7770.
// Classes: engine/CMap.h, engine/CWorld.h, engine/CThing.h, engine/CThingManager.h, engine/CScriptedMapBrush.h and the shared list.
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

void CMap::ScriptedMapBrushAddThings(const CScriptedMapBrush& brush)
{
    std::list<unsigned __int64> things;
    brush.GetThingsToAdd(things);
    CThingManager& manager = World.GetThingManager();
    for (std::list<unsigned __int64>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* thing = manager.GetPThingWithUID(*it);
        if (thing)
            thing->SetAsActivated(true);
    }
}
