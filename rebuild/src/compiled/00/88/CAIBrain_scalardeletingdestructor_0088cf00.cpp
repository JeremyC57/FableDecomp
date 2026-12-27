// CAIBrain's deleting destructor: slot 0 of the class table 0x012780C4.
// Leaf: ??_GCAIBrain@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CF00, length 30 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x008307B0 (??_G), FableWin.pdb 0x02803120 (??_E); it calls ~CAIBrain 0x0088BBE0.
// Thin row: the function stands in the unit of 0x0088BBE0, which writes the class table; no code of its own here.
#include "../src/compiled/00/88/CAIBrain_CAIBrain_0088bbe0.cpp"
