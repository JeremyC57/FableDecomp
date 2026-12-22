// CAnimateThing::GetAllCombinationAnims(std::vector<CAnimSet*>& anims) -- append the address of every combination anim set of the current and the delayed animation to the caller's vector
// Leaf: ?GetAllCombinationAnims@CAnimateThing@@QAEXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@@Z
// Name: Ego_r.pdb and FableWin.pdb ?GetAllCombinationAnims@CAnimateThing@@...; the caller SetMainAnim 0x0070D580 calls this address by it. The catalog label CGraphicBankManager::ProcessLoading is wrong.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070D100, length 156 bytes (padded to 160).
// Callee: vector<CAnimSet*>::_M_insert_overflow 0x0066C3F0 (one copy for the four-byte element vectors).
// Shape: two std::list<CAnimSet> walks (CombinationAnims at +0x58 and +0x64) with the shared STLport push_back expanded: the value is an rvalue homed in the dead argument slot.
// TU: one retail compiland (animate_thing.obj in Ego_r.pdb and FableWin.pdb). The unit is the landed row 0x0070D580, included below with no code of its own here (Option S).
#include "../src/compiled/00/70/CAnimateThing_SetMainAnim_0070d580.cpp"
