// CTCInventoryMap::ConstructRegionExitMarkers(NUISystem::CComponent* pmini_map, CRegion& region) -- add a mini-map marker for every drawn active region exit and scripted entrance hook (core / optional quest-route marker for exits on an active quest card's route) and record each in MiniMapMarkers
// Leaf: ?ConstructRegionExitMarkers@CTCInventoryMap@@AAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FE840, 2379 bytes, thiscall `ret 8`.
// Shape: FableWin.pdb (module tc_inventory_map.obj, S_GPROC32 ConstructRegionExitMarkers): function-scope locals world, world_map,
//   current_region, psprite, pmanager, psprite_real, the two route sets, active_quest_cards, exit_list, objects_list; each loop's
//   S_BLOCK32 chain (pquest_card / ptc_quest_card + quest_region_id / next_region; pthing / ptcd_region_exit / connected_region_id +
//   marker + relative_pos; pthing / ptc_scripted_hook / pentrance / connected_region_id + marker + relative_pos); the TU's
//   `#define for if (0) {} else for` (FableWin's `je; jmp` before each loop; without it the set find split changes, 2696 v 2379);
//   FableWin's three SUCCESS asserts ("Failed success assert on" PeekTC / PeekTCDriver / PeekTC) in their release form, the plain call.
// Header opt-ins: FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE (fable_string.h, FableWin 0x0186D390's if / else text of
//   ?GetLength@CCharString@@QBEJXZ: retail's `xor eax,eax` arm at 0x005FEC97 / 0x005FF008; the default ?: spelling reuses the ebx
//   zero, DIFFER(2395v2379)); FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP / FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP
//   (FableWin accessors read in place at 0x005FEBFF / 0x005FEF6E).
// Thin row of 0x005FABA0 CTCInventoryMap::IsThingAsPosBeingDrawn: that file holds the text of the unit; devices and settings are named there.
#include "../src/compiled/00/5f/CTCInventoryMap_IsThingAsPosBeingDrawn_005faba0.cpp"
