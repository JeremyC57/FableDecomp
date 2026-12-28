// CAnimSet::~CAnimSet(), compiled where the unit uses it, with the bytes of Fable.exe
// Leaf: ??1CAnimSet@@QAE@XZ
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0070E710, the constructor of CAnimateThing, whose lists use it, so its object has it; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070B800, 37 bytes; the callees are named by the unit.
// Name: Ego_r.pdb and FableWin.pdb; compiler-generated in both. std::_Destroy<CAnimSet> 0x0070B870 has the same code. This one stands before the deleting
//   destructor of the class 0x0070B830, the other behind it: its place in Fable.exe: the functions of the animation lists stand from 0x0070B800 to 0x0070BA70 in
//   the order in which the compiler puts them out.
#include "../src/compiled/00/70/CAnimateThing_CAnimateThing_0070e710.cpp"
