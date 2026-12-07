// CThingManager::SaveThingsOnLevelReadyForUnloading(long mapNumber, bool savePersistent, vector<CThing*>& toDelete) -- for every thing on the unloading map: park it in limbo, or queue it for deletion and save its persistent state
// Leaf: ?SaveThingsOnLevelReadyForUnloading@CThingManager@@AAEXJ_NAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005252B0, 312 bytes, `ret 0Ch`. Ego_r.pdb 0x0052EF10 / FableWin.pdb 0x01D31E70 (private, the vector by reference).
// Option S thin row (agent BEH53, 2026-12-07): the body is in the thing_manager.obj owner 0x00523CF0, on the shared headers (engine/CThing.h
//   slot 42 OnNonKillingLevelUnload, the FableWin flag accessors, IS_THING_ALIVE; engine/CQuestManager.h OnDeactivateEntity; CClassFactory
//   GetClassList), calling the real RuntimeSaveEntities 0x005239C0 (was the row-local SavePersistentState stand-in) and push_back 0x00436C80.
#include "../src/compiled/00/52/CThingManager_RuntimeSaveGamePersistentEntitiesInLoadedMaps_00523cf0.cpp"
