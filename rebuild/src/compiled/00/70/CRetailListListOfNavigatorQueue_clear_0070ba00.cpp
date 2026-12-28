// std::_List_base<CAnimateThing::CDelayedAnimation>::clear(), compiled where the unit uses it, with the bytes of Fable.exe
// Leaf: ?clear@?$_List_base@VCDelayedAnimation@CAnimateThing@@V?$allocator@VCDelayedAnimation@CAnimateThing@@@std@@@std@@QAEXXZ
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0070E710, the constructor of CAnimateThing, whose lists use it, so its object has it; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070BA00, 77 bytes; the callees are named by the unit.
// Name: STLport 4.6 (the PDBs have the clear of their own library for the same list). ~CAnimateThing 0x0070BA90 and ClearAllAnims 0x0070EC30 call it for
//   DelayedAnimQueue; the only function of Fable.exe with this code.
#include "../src/compiled/00/70/CAnimateThing_CAnimateThing_0070e710.cpp"
