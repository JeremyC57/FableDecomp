// CTCInventoryMap::CreateMiniMapMarkers(NUISystem::CComponent* parent, CRegion& region) -- builds the mini-map marker sprites of a region
// Retail: Fable.exe (TLC, VC7.1) @ 0x00603000, 9,571 bytes, thiscall `ret 8`.
// Leaf: ?CreateMiniMapMarkers@CTCInventoryMap@@QAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z
// Name: Ego_r.pdb and FableWin.pdb.
// Evidenced: GetParentThing().GetCurrentMapNumber() (FableWin.pdb accessor; 0x005FF190 and 0x00605570 spell it so).
// Fitted, without bytes and without a change of behaviour: (1) the hero block has `parent->AddChild(marker);` in both arms of `if (physics)`; VC7.1 joins the two ends, the
//   bytes are one AddChild at 0x00603552, and the additional block decides that the head of the teleporters' list gets ebx. (2) The traders' loop has `it` declared first and
//   `if (it != traders.end()) do { ... } while (++it != traders.end());`: `it` is loaded again at the top of the loop, 0x00604B40. (3) Three guards that VC7.1 removes,
//   `if (!maps.empty())` before the IsMapLoaded loop and before the creatures' loop, `if (it != creatures.end())` before the inner one; they decide the call of Reset at
//   0x00603838. The same bytes come without them with `#pragma inline_depth(0)` round that call.
// Thin row of 0x005FABA0 CTCInventoryMap::IsThingAsPosBeingDrawn: that file holds the text of the unit; devices and settings are named there.
#include "../src/compiled/00/5f/CTCInventoryMap_IsThingAsPosBeingDrawn_005faba0.cpp"
