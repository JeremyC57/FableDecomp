// std::list<CAnimSet>::~list(), compiled where the unit uses it, with the bytes of Fable.exe
// Leaf: ??1?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAE@XZ
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0070E710, the constructor of CAnimateThing, whose lists use it, so its object has it; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070B910, 25 bytes; the callees are named by the unit.
// Name: FableWin.pdb. Three other functions have the same code and call the same clear 0x0070B8A0; its place in Fable.exe: the functions of the animation
//   lists stand from 0x0070B800 to 0x0070BA70 in the order in which the compiler puts them out.
#include "../src/compiled/00/70/CAnimateThing_CAnimateThing_0070e710.cpp"
