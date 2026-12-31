// CFactionDef::`scalar deleting destructor'(unsigned int flags) -- destroy the definition (0x00456531), then free the object when bit 0 is set
// Leaf: ??_GCFactionDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456515, `ret 4`. Slot 0 of the class table that the constructor 0x004564EB stores.
// Name: the compiler's own name for the function in slot 0 of the class table; CFactionDef::~CFactionDef is virtual in the PDB name sets.
// TU: VC7.1 emits the deleting destructor beside the class table, in a TU whose code stores it. The constructor stores it, so this function comes from
//   that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/45/CFactionDef_CFactionDef_004564eb.cpp"
