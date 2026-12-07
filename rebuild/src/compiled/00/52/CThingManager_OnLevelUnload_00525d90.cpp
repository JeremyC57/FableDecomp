// 00525d90 CThingManager::OnLevelUnload
// Leaf: ?OnLevelUnload@CThingManager@@QAEXJ_N@Z
// Retail 0x00525D90, 74 bytes, `ret 8`. Ego_r.pdb 0x0052FBD0 / FableWin.pdb 0x01D31B50. vector<long>(1, level) expanded inline, passed to
//   OnLevelsUnload 0x00525CD0, its storage freed inline.
// Option S thin row (agent BEH53, 2026-12-07): the body follows OnLevelsUnload in the thing_manager.obj owner 0x00523CF0 (was: this row's
//   body plus an include of 0x00525CD0's row, landing beh51 R37-4); retail keeps `levels` in registers because OnLevelsUnload's body is visible.
#include "../src/compiled/00/52/CThingManager_RuntimeSaveGamePersistentEntitiesInLoadedMaps_00523cf0.cpp"
