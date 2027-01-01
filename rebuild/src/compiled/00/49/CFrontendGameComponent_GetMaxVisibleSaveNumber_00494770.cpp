// CFrontendGameComponent::GetMaxVisibleSaveNumber() -- how many save names fit on the screen from the scroll offset: at most 8
// Leaf: ?GetMaxVisibleSaveNumber@CFrontendGameComponent@@ABEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00494770, 53 bytes.
// Name: Ego_r.pdb and FableWin.pdb, private. Called by Input 0x004963A0 at 0x004968F2, 0x0049694E, 0x0049695B and 0x004969A7.
// The difference is unsigned: a scroll offset behind the last name gives 8.
// Option S thin row: the function stands in the unit of Input 0x004963A0, included below; no code of its own.
#include "../src/compiled/00/49/CFrontendGameComponent_Input_004963a0.cpp"
