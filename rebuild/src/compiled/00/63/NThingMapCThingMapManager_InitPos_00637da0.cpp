// NThingMap::CThingMapManager::InitPos(const C2DCoordI& pos, CMapCellPosInfo& pos_info, long layer) const -- resolves a world cell position to its game-map cell (128-unit cells) and the position relative to that map's origin at the given mapwho level
// Leaf: ?InitPos@CThingMapManager@NThingMap@@IBEXABVC2DCoordI@@AAVCMapCellPosInfo@2@J@Z
// Option S unit (NF560, 2026-11-30; F556-15, NF547-1 / R503-1, the 0x00637E70 form): this function's one body lives in its retail TU-mate's row
//   0x00637FC0 (NThingMap::CThingMapManager::PlaceThing, the strong definer of the unit, on engine/CThingMapManager.h PLACE_PASS27), included
//   below with no code of its own; that object's copy reads EQ at this address (pk --addrs). Before the unit this row defined the stand-in self
//   ?InitPos@CThingMapManager@NThingMap@@QAEXABVC2DCoordI@@AAUCMapwhoPos@2@J@Z on a row-local NThingMap view (a second body beside the owner's strong
//   PDB-spelled copy, which NF556's 0x00637E70 binds). Ego_r.pdb / FableWin.pdb ?InitPos@CThingMapManager@NThingMap@@IBEXABVC2DCoordI@@AAVCMapCellPosInfo@2@J@Z
//   (protected const; the cell info by reference); retail `ret 0Ch`.
#include "../src/compiled/00/63/NThingMapCThingMapManager_PlaceThing_00637fc0.cpp"
