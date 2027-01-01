// CMiniMapDisplay::IsThingAsPosBeingDrawn(const C3DVector& pos) const -- false when an enabled edge (four flags at +0x40..+0x43) excludes the position's Z (+8) or Y (+4) against the mini-map's two edge limits, true otherwise
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00829D20, length 105 bytes (padded to 112).
// Label correction: the catalog "CGameTimeManager::IsDaybreak" is propagated over the byte-identical twin shape; the
// function sits among CMiniMapDisplay methods (0x00829CE0 GetRelativePosOnMap, 0x00829D90 InitialiseMiniMapFileLoading_Region).
// Globals: PRISON_MINIMAP_CHANGE_Z 0x01272580 and HEADSMANS_HILL_MINIMAP_CHANGE_Y 0x01272584.
// Shape: four `if (flag && compare) return false;` tests; `>` gives `test ah,41h ; je`, `<=` gives `test ah,41h ; jnp`.
// Leaf: ?IsThingAsPosBeingDrawn@CMiniMapDisplay@@QBE_NABVC3DVector@@@Z
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up IsPositionInsideClipEdges (in no PDB name set) to its own
//   class's PDB name ?IsThingAsPosBeingDrawn@CMiniMapDisplay@@QBE_NABVC3DVector@@@Z (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x00648820.
// Option S thin row: the unit is the row of DrawMap 0x0082BE60, which reads the same two file statics; this function stands there.
#include "../src/compiled/00/82/CMiniMapDisplay_DrawMap_0082be60.cpp"
