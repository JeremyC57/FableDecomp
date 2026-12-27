// CEnginePrimitiveRenderUtil::`scalar deleting destructor'(unsigned int) -- calls ~CBaseClassNonCopyable (0x0099A300), then frees `this` when bit 0 of flags is set
// Leaf: ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8B600, 30 bytes.
// Identity: slot 0 of the class's table 0x012A3BD0, which the constructor 0x00B8B5E0 stores, and of no other table.
// Shape: the class has no destructor of its own (compiler-made in both PDBs), so the base's is called directly.
// Option S thin row: the unit 0x00B8B630 stores the class's table, so VC7.1 makes this function there as a pick-any COMDAT, with retail's bytes; it is
//   included below with no code of its own.
#include "../src/compiled/00/b8/CEngineBillboardGenerator_CEngineBillboardGenerator_00b8b630.cpp"
