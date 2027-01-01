// CFrontendGameComponent::GetMaxVisibleWorldNumber() -- how many world names fit on the screen from the scroll offset: at most 8
// Leaf: ?GetMaxVisibleWorldNumber@CFrontendGameComponent@@ABEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00494680, 53 bytes.
// Name: Ego_r.pdb and FableWin.pdb, private. Called by Input 0x004963A0 at 0x00496759, 0x004967B5, 0x004967C2 and 0x0049680E.
// The difference is unsigned: a scroll offset behind the last name gives 8.
// Option S thin row: the function stands in the unit of Input 0x004963A0, included below; no code of its own.
#include "../src/compiled/00/49/CFrontendGameComponent_Input_004963a0.cpp"
