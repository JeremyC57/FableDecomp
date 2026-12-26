// CEngineInternalPrimitive2DMorphedAnimatedMesh::CEngineInternalPrimitive2DMorphedAnimatedMesh() -- the morphed 2D animated-mesh primitive: the 2D animated mesh built as type 0x26 with flags 0x80000000, then this class's vtable and the morph info member
// Leaf: ??0CEngineInternalPrimitive2DMorphedAnimatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9710, 264 bytes (plain `ret`); vtable 0x012A7ADC (rtti-vtables.tsv: slot 32
//   0x00BD9820); the inlined 2D base's own vtable store is dead and dropped.
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the vtable is
//   CEngineInternalPrimitive2DMorphedAnimatedMesh's (Ego_r.pdb 412 bytes: Morph +0x154).
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long) @ 0x00B8FF00, CBaseClass ctor
//   @ 0x0099A2D0 (x5), malloc @ 0x00BFEA0E, CEngineInternalPrimitiveMorphInfo ctor @ 0x00BAA250 (out of line, +0x150).
// Layout and shape: the 2D animated mesh ctor 0x00BD94E0 (same TU model) through its inline (type, flags) constructor, as
//   chunk 211's CEngineInternalPrimitiveMorphedAnimatedMesh (0x00BD9940) adds its out-of-line MorphInfo member.
// Class table kit (C_PRIMTAB_3): the row-local models are replaced by the shared headers with the class's whole virtual table; the constructor's full PDB
//   name stands in FableWin.pdb only (one PDB), and so does the protected (type, mask) constructor it expands.
// Option S thin row: retail has this constructor and the factory 0x00BD6B90 in one object, engine_primitive_manager_animated_meshes.obj (FableWin.pdb), and expands it there;
//   nothing in Fable.exe calls or names this address. The factory's unit defines it with the inline keyword and emits it as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEnginePrimitiveManager2DAnimatedMeshes_CreateInternalPrimitive_00bd6b90.cpp"
