// Leaf: ?GetThingLayerCellPositions@CThingMapManager@NThingMap@@IBEXMABVC2DVector@@JAAVCMapCellPosInfoGroup@2@@Z
// CThingMapManager::GetThingLayerCellPositions(float radius, const C2DVector& pos, long layer, CMapCellPosInfoGroup* group) -- the layer's cell positions of the four corners of the square of half-size `radius` around `pos`
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00637E70, length 191 bytes, `ret 10h`.
// Callees: __ftol2 @ 0x00BFEA70 (the four truncations), CThingMapManager::InitPos(const C2DCoordI&, CMapCellPosInfo*, long)
//   @ 0x00637DA0 (engine_api.tsv).
// Layout: engine/CThingMapManager.h (Ego_r.pdb, no members are read here); CMapCellPosInfoGroup (Ego_r.pdb, 68 bytes):
//   Layer +0, TLPos +4, TRPos +0x14, BLPos +0x24, BRPos +0x34 (CMapCellPosInfo, 16 bytes each).
// Shape: the layer is stored first; the min and max corners are C2DCoordI(long, long) temporaries built from the
//   truncated `pos - radius` / `radius + pos` components (X then Y); the top-right and bottom-left corners are new
//   C2DCoordI locals mixing them (bottom-left declared first: that fixes retail's copy order), and the four InitPos
//   calls run top-left, top-right, bottom-left, bottom-right.
// Option S unit (NF556, 2026-11-30; NF547-1 / R503-1, as NF549's 0x00A01F50): this function's one body lives in its retail TU-mate's row
//   0x00637FC0 (NThingMap::CThingMapManager::PlaceThing, the strong definer of the unit, on engine/CThingMapManager.h PLACE_PASS27), included
//   below with no code of its own; that object's copy reads EQ at this address (pk --addrs). Before the unit this row defined the global-class
//   stand-in on a row-local CMapCellPosInfoGroup view (a second body beside the owner's strong PDB-spelled copy). Ego_r.pdb / FableWin.pdb
//   ?GetThingLayerCellPositions@CThingMapManager@NThingMap@@IBEXMABVC2DVector@@JAAVCMapCellPosInfoGroup@2@@Z (protected const; the group by reference).
#include "../src/compiled/00/63/NThingMapCThingMapManager_PlaceThing_00637fc0.cpp"
