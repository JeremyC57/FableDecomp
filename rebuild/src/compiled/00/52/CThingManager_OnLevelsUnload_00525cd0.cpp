// CThingManager::OnLevelsUnload(const std::vector<long>& levels, bool saveThings) -- collect the things of every unloading level, let each run its OnLevelUnload, kill them all (not immediately), then process the deaths
// Leaf: ?OnLevelsUnload@CThingManager@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00525CD0, 179 bytes, `ret 8`. Ego_r.pdb 0x0052F080 / FableWin.pdb 0x01D31BD0.
// Option S thin row (agent BEH53, 2026-12-07): BEH51's header port (landing beh52 held_uLU: engine/CThingManager.h _LEVELSUNLOAD, CThing.h
//   ORIGINAL_VTABLE slot 43, STLport vectors and def42's functors) moved into the thing_manager.obj owner 0x00523CF0, where the real
//   SaveThingsOnLevelReadyForUnloading 0x005252B0 body precedes it; the same-TU SaveThings stand-in (R51-A / R52-1) is gone. Callees: SaveThings
//   0x005252B0, the vcall{172} thunk ??_9@$BKM@AE 0x005271B0 (&CThing::OnLevelUnload), CThing::Kill 0x004C9B80, UpdateDeaths 0x0051F070.
#include "../src/compiled/00/52/CThingManager_RuntimeSaveGamePersistentEntitiesInLoadedMaps_00523cf0.cpp"
