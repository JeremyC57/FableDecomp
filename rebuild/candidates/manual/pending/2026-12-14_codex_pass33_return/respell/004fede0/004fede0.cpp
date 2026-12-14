// Leaf: ?UnloadLevel@CWorldMap@@IAEXJ@Z
#define FABLE_RETAIL_VISITED_CENGINEMANAGER_PASS32
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_UNLOADLEVEL_DECL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_LEVELMAPS
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CMap.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThingManager.h"
#include "engine/CThingMapManager.h"
#include "engine/CNavigatorManager.h"
#include "engine/CEngineManager.h"
#include "stlport/fable_algorithm.h"

void CWorldMap::UnloadLevel(long map)
{
    Maps[map].Activated = false;
    LoadedMaps.erase(std::find(LoadedMaps.begin(), LoadedMaps.end(), map));
    CEngineManager::Get().SetMapAsUnloaded(map);
    World.GetThingManager().OnLevelUnload(map, true);
    Maps[map].PMap.Reset(0);
    PThingMapManager->RemoveGameMap(map);
    if (World.GetNavigatorManager().IsNavigationMapLoaded(map))
        World.GetNavigatorManager().RemoveNavigationMap(map);
}
