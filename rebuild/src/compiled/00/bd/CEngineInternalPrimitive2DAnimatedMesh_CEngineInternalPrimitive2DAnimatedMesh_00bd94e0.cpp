// CEngineInternalPrimitive2DAnimatedMesh::CEngineInternalPrimitive2DAnimatedMesh() -- the 2D animated-mesh primitive: the animated-mesh primitive built as type 0x25 with flags 0x80000000, then this class's vtable and a zeroed object bounding sphere
// Leaf: ??0CEngineInternalPrimitive2DAnimatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD94E0, 253 bytes (plain `ret`); vtable 0x012A7A44 (stored after the inlined
//   CEngineInternalPrimitiveAnimatedMesh constructor's 0x012A79B4; rtti-vtables.tsv slot 0 0x00BD96F0).
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the vtable is
//   CEngineInternalPrimitive2DAnimatedMesh's (Ego_r.pdb 340 bytes: Initialised +0x12C, Layer, ClipBox, ObjectBoundingSphere +0x144).
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long) @ 0x00B8FF00, CBaseClass ctor
//   @ 0x0099A2D0 (x5), malloc @ 0x00BFEA0E (the cache map's header node).
// Layout and shape: the sibling CEngineInternalPrimitiveAnimatedMeshFromFile ctor 0x00BD9830 (chunk 211 model) through the
//   inline (type, flags) constructor; retail sits 4 below the PDB from the animated mesh's RenderInfo on (the 2D members at
//   +0x128); the bounding sphere's inline constructor zeroes its four words after the vtable store (integer zeroes through
//   the shared ebx).
// Class table kit (C_PRIMTAB_3): the row-local models are replaced by the shared headers with the class's whole virtual table; the constructor's full PDB
//   name stands in FableWin.pdb only (one PDB), and so does the protected (type, mask) constructor it expands.
// Option S thin row: retail has this constructor and the factory 0x00BD6B90 in one object, engine_primitive_manager_animated_meshes.obj (FableWin.pdb), and expands it there;
//   nothing in Fable.exe calls or names this address. The factory's unit defines it with the inline keyword and emits it as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEnginePrimitiveManager2DAnimatedMeshes_CreateInternalPrimitive_00bd6b90.cpp"
