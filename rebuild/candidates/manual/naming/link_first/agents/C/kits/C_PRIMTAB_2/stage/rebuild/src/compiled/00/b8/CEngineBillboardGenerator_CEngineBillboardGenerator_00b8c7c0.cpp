// CEngineBillboardGenerator::~CEngineBillboardGenerator() -- billboard generator destructor (compiler-generated): the PixelShader and VertexShader members' destructors (each drops its shader data reference, then the CShaderBase vtable), then the CEngineComponent base at +4 and the CEnginePrimitiveRenderUtil / CBaseClassNonCopyable base
// Leaf: ??1CEngineBillboardGenerator@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8C7C0, 102 bytes, thiscall, tail `jmp ??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300), two copies.
// Identity (proven): sole caller is the slot-0 scalar deleting destructor 0x00B8C7A0 (call at 0x00B8C7A3) of vtable 0x012A3BF4
//   (RTTI .?AVCEngineBillboardGenerator@@ : CEnginePrimitiveRenderUtil : CBaseClassNonCopyable : CBaseClass, + CEngineComponent at
//   mdisp 4); Ego_r.pdb ??1CEngineBillboardGenerator@@UAE@XZ / ??_GCEngineBillboardGenerator@@UAEPAXI@Z; the body walks Ego_r's
//   CEngineBillboardGenerator members VertexShader +0x10 / PixelShader +0x18 and stores the CPixelShader (0x0129A054), CVertexShader
//   (0x0129B3D0) and CShaderBase (0x0129A030) vtables. No store of its own vtable: the destructor is compiler-generated (as is
//   CEnginePrimitiveRenderUtil's, whose vtable is never stored either). The catalog label is right.
// Callees: the shader data's slot-0 deleting destructor (push 1), ~CEngineComponent 0x00B59730 (this+4), ~CBaseClassNonCopyable 0x0099A300.
// Layout: CEngineComponent re-declared over its real vtable (engine/CEngineComponent.h is the flattened donor layout with a
//   `void* __vftable` word; same members GlobalPointerAddress +0x04, RenderEnabled +0x08, KeepAlive +0x09).
// Layout: Ego_r (engine/CEngineBillboardGenerator.h and engine/CVertexShader.h are the flattened donor layouts with `void* __vftable`
//   words and byte-array members, so the classes are re-declared with their real bases): CEngineComponent (12 bytes:
//   GlobalPointerAddress, RenderEnabled, KeepAlive) at +4; CPixelShader / CVertexShader = CShaderBase vptr + Data; the shader
//   data reference counts are Ego_r's CPixelShaderData::ReferenceCount +0x08 and CVertexShaderData::ReferenceCount +0x10.
// Shape: PDB ??1CPixelShader@@UAE@XZ / ??1CVertexShader@@UAE@XZ (user dtors: own vtable store) = `if (Data) Data->Release();` with the
//   PDB's private ?Release@CPixelShaderData@@AAEXXZ = `if (--ReferenceCount == 0) delete this;` (private virtual ??1..EAE: `push 1 ;
//   call [vtbl]`); ??1CShaderBase@@MAE@XZ protected virtual (its vtable store). VC7.1's generated destructor converts `this` to the
//   CEngineComponent base with the null-checked adjustment (`test esi,esi ; je -> xor ecx,ecx`), which duplicates the tail.
// Compiler-generated destructor (EXTRA_RULES 2026-12-19), four conditions: (1) Ego_r.pdb and FableWin.pdb both flag ~CEngineBillboardGenerator compgen=1; (2) the body
//   stores only the tables of its members CPixelShader and CVertexShader and of CShaderBase; (3) the class declares no destructor and the compiler's own equals
//   retail; (4) the PDB spelling, called by slot 0 of the class's table 0x012A3BF4 (0x00B8C7A0).
// Option S thin row: the row of the constructor 0x00B8B630, ??0CEngineBillboardGenerator@@QAE@XZ, stores the class's tables, so VC7.1 makes this function there
//   as a pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that function a second time before,
//   only to make the compiler write the tables.
#include "../src/compiled/00/b8/CEngineBillboardGenerator_CEngineBillboardGenerator_00b8b630.cpp"
