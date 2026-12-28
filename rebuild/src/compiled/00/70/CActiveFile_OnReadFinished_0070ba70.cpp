// std::list<CAnimateThing::CDelayedAnimation>::~list(), compiled where the unit uses it, with the bytes of Fable.exe
// Leaf: ??1?$list@VCDelayedAnimation@CAnimateThing@@V?$allocator@VCDelayedAnimation@CAnimateThing@@@std@@@std@@QAE@XZ
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0070E710, the constructor of CAnimateThing, whose lists use it, so its object has it; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070BA70, 25 bytes; the callees are named by the unit.
// Name: FableWin.pdb. The other function with this code that calls clear 0x0070BA00 is ~_List_base 0x0070BA50; its place in Fable.exe: the functions of the
//   animation lists stand from 0x0070B800 to 0x0070BA70 in the order in which the compiler puts them out.
#include "../src/compiled/00/70/CAnimateThing_CAnimateThing_0070e710.cpp"
