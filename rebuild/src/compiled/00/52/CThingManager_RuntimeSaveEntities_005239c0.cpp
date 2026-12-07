// CThingManager::RuntimeSaveEntities(long section, const vector<CThing*>& things, bool gamePersistent) -- save a section's things into the runtime persistence: game-persistent ones as a binary stream (clearing the script form) or as script text (clearing the binary form), level-persistent ones as script text
// Leaf: ?RuntimeSaveEntities@CThingManager@@QAEXJABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005239C0, 379 bytes, thiscall `ret 0Ch`. Ego_r.pdb 0x0052E3A0 / FableWin.pdb 0x01D34740 (thing_manager.obj in both).
// Option S thin row (agent BEH53, 2026-12-07): the body is in the thing_manager.obj owner 0x00523CF0, on the shared headers, after
//   SetGamePersistentSaveData 0x00523860 as in retail; it replaces this row's row-local models and the same-TU stand-ins of the two savers
//   0x00521EB0 / 0x00522160 (the owner holds their real bodies) and the made-up helpers SaveThingScript / SaveThingBinary / GetThingSectionName /
//   GrowThingVectorStorage.
#include "../src/compiled/00/52/CThingManager_RuntimeSaveGamePersistentEntitiesInLoadedMaps_00523cf0.cpp"
