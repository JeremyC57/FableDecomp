// CVillageTaskHorn::~CVillageTaskHorn() -- the implicit destructor: the two pointer members, then ~CVillageTaskBase in place and ~CBaseObject
// Leaf: ??1CVillageTaskHorn@@UAE@XZ
// Flags: /O2 /Oy /W3 /d2inlS10
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EE0C; the deleting destructor 0x0065EDF0 calls it.
// Both PDBs mark the destructor as compiler-generated.
// Thin row: the file of CTCVillage::UpdateHornTasks 0x0065BE6C, which creates the tasks, writes the class table and with it this function.
#include "../src/compiled/00/65/CTCVillage_UpdateHornTasks_0065be6c.cpp"
