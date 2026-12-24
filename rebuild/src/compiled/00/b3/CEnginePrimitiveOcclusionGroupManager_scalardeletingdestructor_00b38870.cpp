// CEnginePrimitiveOcclusionGroupManager::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the destructor of the base
//   class CEnginePrimitiveManagerOcclusionBase 0x00B38590, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B38870, 30 bytes, thiscall, `ret 4`; class table 0x012A1308 (retail RTTI .?AVCEnginePrimitiveOcclusionGroupManager@@) slot 0.
// Name: Ego_r.pdb; FableWin.pdb has the vector form ??_E of the same destructor.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table, in an object whose code stores the table. The constructor of
//   CEnginePrimitiveRenderer 0x00B33B50 creates the manager and stores 0x012A1308, so its file is included with no code of its own.
#include "../src/compiled/00/b3/CEnginePrimitiveRenderer_CEnginePrimitiveRenderer_00b33b50.cpp"
