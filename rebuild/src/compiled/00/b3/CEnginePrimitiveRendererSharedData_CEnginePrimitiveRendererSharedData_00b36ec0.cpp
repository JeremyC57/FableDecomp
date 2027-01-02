// CEnginePrimitiveRendererSharedData::~CEnginePrimitiveRendererSharedData() -- destroy the 40 embedded pixel shaders in reverse order (each releases its shared CPixelShaderData, deleting it at zero references), then the CBaseClassNonCopyable base
// Leaf: ??1CEnginePrimitiveRendererSharedData@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x00B36CE0: the unit of the constructor of CEnginePrimitiveRendererSharedData. FableWin.pdb and Ego_r.pdb have both in Engine_Primitive_Renderer.obj, one after the other, in FableWin without lines.
//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/b3/CEnginePrimitiveRendererSharedData_CEnginePrimitiveRendererSharedData_00b36ce0.cpp"
