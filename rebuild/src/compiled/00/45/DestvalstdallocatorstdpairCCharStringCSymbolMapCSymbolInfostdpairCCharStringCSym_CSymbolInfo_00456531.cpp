// CFactionDef::~CFactionDef() -- destroy AlliedFactions, then EnemyFactions, then the CParentDefClassBase part (the compiler's own destructor)
// Leaf: ??1CFactionDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456531; its caller is the deleting destructor 0x00456515.
// Name: all three PDB name sets.
// TU: the class has no destructor of its own, so VC7.1 writes this one beside the deleting destructor, in the TU whose code stores the class table: the constructor's
//   translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/45/CFactionDef_CFactionDef_004564eb.cpp"
