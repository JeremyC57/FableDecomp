// CEnginePrimitiveManagerParticleMeshGroup::~CEnginePrimitiveManagerParticleMeshGroup() -- compiler-generated destructor: release the five pixel shaders and the displacement vertex shader, destroy the point-light vertex-shader array, then ~CEnginePrimitiveManagerOcclusionBase
// Leaf: ??1CEnginePrimitiveManagerParticleMeshGroup@@UAE@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC3C20, 217 bytes, thiscall, tail jump to ~CEnginePrimitiveManagerOcclusionBase 0x00B38590.
// Identity (proven): the sole caller 0x00BC3C03 is the scalar deleting destructor 0x00BC3C00, slot 0 of vtable 0x012A63B8
//   (rtti-vtables.tsv / COL: .?AVCEnginePrimitiveManagerParticleMeshGroup@@ : CEnginePrimitiveManagerMeshBase :
//   CEnginePrimitiveManagerOcclusionBase : CEnginePrimitiveManager : CEnginePrimitiveRenderUtil : CBaseClassNonCopyable : CBaseClass,
//   one chain, mdisp 0). No vtable store of its own: compiler-generated (Ego_r / FableWin ??1CEnginePrimitiveManagerParticleMeshGroup
//   @@UAE@XZ). CEnginePrimitiveManagerMeshBase has no data members and an implicit dtor (no store before the tail jump), so the jump
//   lands directly in ~CEnginePrimitiveManagerOcclusionBase (??1CEnginePrimitiveManagerOcclusionBase@@UAE@XZ, bound). Catalog label right.
// Layout: Ego_r.pdb members at retail offsets (CArray 12 vs 16 bytes): VertexShadersMeshPointLights +0x20 (CArray<CVertexShader>:
//   elements destroyed through the virtual `push 0 ; call [vt]`, stride 8), VertexShaderDisplacement +0x2C, PixelShader +0x34,
//   PixelShaderStipple +0x3C, PixelShaderAdditiveAlpha +0x44, PixelShaderAdditiveAlphaStipple +0x4C, PixelShaderDisplacement +0x54,
//   ConstantBlock[40] +0x5C (trivial). The bases are local models: engine/CEnginePrimitiveManagerParticleMeshGroup.h is a flattened
//   record and the landed ~CEnginePrimitiveManagerOcclusionBase 0x00B38590 uses address-suffixed stand-ins (NOTES.md "Header debt").
// Shape: CVertexShader / CPixelShader inline virtual dtors (as the chunk 668 ~CRenderManager2D model): local copy of Data,
//   `dec [data+ReferenceCount]`, the private virtual ~C*ShaderData deleting call with 1, then the CShaderBase vtable 0x0129A030
//   store (FableWin ??1CShaderBase@@MAE@XZ, protected virtual, empty); VC7.1 keeps both vtable constants in ebx/edi.
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate), ~CEnginePrimitiveManagerOcclusionBase 0x00B38590; vtables CPixelShader
//   0x0129A054, CShaderBase 0x0129A030, CVertexShader 0x0129B3D0.
// Option S thin row: the row of the constructor 0x00BC34D0 stores the class's table, so VC7.1 makes the deleting destructor and this destructor there
//   as pick-any COMDATs, with retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/bc/CEnginePrimitiveManagerParticleMeshGroup_CEnginePrimitiveManagerParticleMeshGroup_00bc34d0.cpp"
