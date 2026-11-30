// Leaf: ?GetCellsForThingLayerCellPositions@CThingMapManager@NThingMap@@IAEXAAVCMapCellPosInfoGroup@2@@Z
// CThingMapManager::GetCellsForThingLayerCellPositions(CMapCellPosInfoGroup* group) -- resolve the cell of each of the four corner positions, leaving a corner's cell null when it repeats an earlier corner
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00637B10, length 305 bytes, `ret 4`. No callees (`this` unused).
// Layout: CMapCellPosInfoGroup / CMapCellPosInfo as the landed GetThingLayerCellPositions 0x00637E70 (Ego_r.pdb:
// Layer +0, TL/TR/BL/BR +4/+0x14/+0x24/+0x34, each {PMapInfo, LocalPos, PCell}); CThingMapInfo {PThingMap, RefCount};
// NThingMap::CThingMap as the landed Clear 0x0085CEC0 (MapwhoLevelInfo +0x04, Cells +0x14) with the same inline
// GetCell(unsigned char level, x, y) = Cells[level][MapwhoLevelInfo[level].Extents.X * y + x].
// engine/CThingMapManager.h (Ego_r.pdb) is used for `this` (no member is read).
// Shape: each corner's PCell is zeroed first, then filled when it has a map and is not the same map+position as an
// already-resolved neighbour (TR vs TL, BL vs TL, BR vs BL then TR); C2DCoordI equality compares X then Y.
// Each corner's map info is a named local (kept in a register for the later compares) and the cell comes from an
// inline GetMapCell(info, long layer, pos) (the layer is loaded as a long and narrowed with `movzx ecx,cl`).
// Option S unit (NF556, 2026-11-30; NF547-1 / R503-1, as NF549's 0x00A01F50): this function's one body lives in its retail TU-mate's row
//   0x00637FC0 (NThingMap::CThingMapManager::PlaceThing, the strong definer of the unit, on engine/CThingMapManager.h PLACE_PASS27), included
//   below with no code of its own; that object's copy reads EQ at this address (pk --addrs). Before the unit this row defined the global-class
//   stand-in on a row-local CMapCellPosInfoGroup view (a second body beside the owner's strong PDB-spelled copy). Ego_r.pdb / FableWin.pdb
//   ?GetCellsForThingLayerCellPositions@CThingMapManager@NThingMap@@IAEXAAVCMapCellPosInfoGroup@2@@Z (protected; the nested NThingMap::CMapCellPosInfoGroup by reference).
#include "../src/compiled/00/63/NThingMapCThingMapManager_PlaceThing_00637fc0.cpp"
