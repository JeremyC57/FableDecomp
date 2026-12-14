// CWorldMap::UnloadLevel(long) -- unload one map: mark it inactive, drop it from the loaded-map list, remove it from the engine, the thing manager, the map's own pointer, the thing-map manager and the navigator
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe @ 0x004FEDE0, 222 bytes, `ret 4`. PDB ?UnloadLevel@CWorldMap@@IAEXJ@Z (protected)
// Callees: SGI __find<long*>(first, last, const long&, random_access_iterator_tag) 0x0050E540 (`__fastcall`, landed
// global_Find0050e540), memmove 0x00BFEAE6, CTBaseSingleton<CEngineManager>::Get 0x00436FB0 (`__fastcall`; manifest
// "CGameJoystickManager Get" is a byte twin), CEngineManager::SetMapAsUnloaded(long) 0x00640430 (NF345: Ego_r.pdb
// name set; ego_r.exe UnloadLevel / UnloadRegion call SetMapAsUnloaded; RemoveMap is 0x006403D0, called by RemoveLevel / DeleteAllLevels / ~CWorldMap), CWorld virtual slot 3
// GetThingManager (0x0049E1B0), CThingManager::OnLevelUnload(long, bool) 0x00525D90 (manifest
// "CLandscapeGPUUpdateQueue::AddTask"), operator delete 0x00BFE9BC, NThingMap::CThingMapManager::RemoveGameMap(long)
// 0x00638340, CNavigatorManager::IsNavigationMapLoaded(long) const 0x00A14E80, RemoveNavigationMap(long) 0x00A155D0.
// Retail offsets: CWorldMap World +0x08, PThingMapManager +0x10, Maps +0x20 (CMapInfo 0x48 bytes: PMap +0x10,
// Activated +0x26), LoadedMaps (CArray<long>) +0x90 (PDB +0xAC); CWorld NavigatorManager +0x48.
// Shape: the find body sits above the caller (auto_inline off) and takes its empty iterator tag by const reference
// (user ctor): VC7.1 then places the tag at the live `map` slot and keeps `map` in edi across the call; the inline single-element erase copies
// the tail down when `pos + 1` is not the end; the map pointer is cleared by an inline release (count re-read after
// the decrement) followed by zero stores.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The landed 0x0050E540 body (same TU), defined above the caller under auto_inline(off) so VC7.1 knows it does not
//   write `value` (retail keeps `map` in edi across the call).
//   Binder port (DEF70, run tmap): the manager is the shared NThingMap::CThingMapManager (was a row-local global struct of the same name), so the
//   call binds ?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z (Ego_r.pdb 0x00678F40 / FableWin.pdb 0x0221FF20). Bytes unchanged.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004fede0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
