// [thunk] CEnginePrimitiveRenderer::`vector deleting destructor' `adjustor{616}' -- the deleting destructor as called through the CEngineComponent base at +0x268:
//   moves `this` back by 616 and jumps to CEnginePrimitiveRenderer::`scalar deleting destructor' 0x00B38D10
// Leaf: ??_ECEnginePrimitiveRenderer@@WCGI@AEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B38CC0, 11 bytes (`sub ecx,268h ; jmp 0x00B38D10`); class table 0x012A1348 (the CEngineComponent part of
//   CEnginePrimitiveRenderer) slot 0.
// Name: Ego_r.pdb and FableWin.pdb.
// TU: VC7.1 emits the thunk as a pick-any COMDAT beside the class table, in an object whose code stores the table. The constructor
//   CEnginePrimitiveRenderer::CEnginePrimitiveRenderer 0x00B33B50 stores 0x012A1348, so its file is included with no code of its own.
#include "../src/compiled/00/b3/CEnginePrimitiveRenderer_CEnginePrimitiveRenderer_00b33b50.cpp"
