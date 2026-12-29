// CEnginePrimitiveRenderer2D::AddPrimitiveManager(const CCountedPointer<CEnginePrimitiveManager>& manager) -- append the counted manager pointer to PrimitiveManagers (STLport push_back), then register the raw manager with the global primitive type info
// Leaf: ?AddPrimitiveManager@CEnginePrimitiveRenderer2D@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B4ABB0, 94 bytes, thiscall, `ret 4` through the tail jump (the manager's Data
//   is written over the dead argument slot and RegisterPrimitiveManager pops it).
// Identity (proven): Ego_r.pdb (0x009EB610) and FableWin.pdb (0x02D9D980) ?AddPrimitiveManager@CEnginePrimitiveRenderer2D@@
//   AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z; all 5 callers (0x00B4AD7D..0x00B4AE5F) sit in the next function
//   0x00B4AC10, the renderer ctor. The twin of the 3D CEnginePrimitiveRenderer::AddPrimitiveManager 0x00B33AE0.
// Callees: std::vector<CCountedPointer<CEnginePrimitiveManager> >::_M_insert_overflow 0x00B38BB0, CEnginePrimitiveTypeInfo::RegisterPrimitiveManager
//   0x00B8FAD0 on NEngineInternal::GPPrimitiveTypeInfo 0x01436E84.
// Unit: both PDBs have this function and the constructor in Engine_Primitive_Renderer_2D.obj. Its one body stands in the file of the
//   constructor 0x00B4AC10, taken in below; this row has no code of its own.
#include "../src/compiled/00/b4/CEnginePrimitiveRenderer2D_CEnginePrimitiveRenderer2D_00b4ac10.cpp"
