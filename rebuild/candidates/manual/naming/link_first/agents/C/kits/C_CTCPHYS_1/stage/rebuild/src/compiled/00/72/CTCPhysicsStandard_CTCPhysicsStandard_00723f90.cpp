// CTCPhysicsStandard::~CTCPhysicsStandard() -- delete the owned physics mesh info, then the compiler's own ~CTCPhysicsBase in line: release the physics definition, ~CTCBase
// Leaf: ??1CTCPhysicsStandard@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00723F90, 57 bytes, tail `jmp ~CTCBase` 0x00686830. Name: Ego_r.pdb and FableWin.pdb.
//   Called by the deleting destructors 0x00725EF0 (CTCPhysicsControlled) and 0x00727200 (CTCPhysicsNavigator), whose own destructors are the compiler's.
// TU: the function stands in the file of the constructor 0x00723FD0, in front of it; that file is included with no code of its own.
#include "../src/compiled/00/72/CTCPhysicsStandard_CTCPhysicsStandard_00723fd0.cpp"
