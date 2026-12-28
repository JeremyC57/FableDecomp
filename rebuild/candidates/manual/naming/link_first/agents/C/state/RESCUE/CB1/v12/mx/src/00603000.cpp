// CTCInventoryMap::CreateMiniMapMarkers(NUISystem::CComponent* pmini_map, CRegion& region) -- builds the mini-map marker sprites of a region
// Retail: Fable.exe (TLC, VC7.1) @ 0x00603000, 9,571 bytes, thiscall `ret 8`.
// Leaf: ?CreateMiniMapMarkers@CTCInventoryMap@@QAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Shape: FableWin.pdb (S_GPROC32 CreateMiniMapMarkers) gives the locals, their names and their scopes, and the TU's `#define for if (0) {} else for`; GetParentThing()
//   .GetCurrentMapNumber() is spelt as in 0x005FF190 and 0x00605570.
// Fitted, without a change of behaviour: (1) `const CUIMiniMapMarker& mini_map_marker` in the first loop, used once; there is no such local in FableWin.pdb. Without it
//   two registers differ from +0xE on, the length is the same. (2) `pmini_map->AddChild(psprite);` stands in both arms of `if (phero->GetPhysicsTC())`; VC7.1 joins
//   the two ends, the code has one AddChild at 0x00603552. FableWin has it once, after the `if`; spelt so the function has 9,555 bytes.
//   (3) The map's iterator is kept in a local before it is compared with end(); FableWin has a reference `graphic_name` instead, which changes the order at +0x31.
// Thin row of 0x005FABA0 CTCInventoryMap::IsThingAsPosBeingDrawn: that file holds the text of the unit; devices and settings are named there.
#include "../src/compiled/00/5f/CTCInventoryMap_IsThingAsPosBeingDrawn_005faba0.cpp"
