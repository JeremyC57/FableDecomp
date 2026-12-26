// CEngineInternalPrimitiveMorphedAnimatedMesh::CEngineInternalPrimitiveMorphedAnimatedMesh() -- the animated-mesh primitive built as type 0xb with flags 0xa, then this class's vtable and its morph info
// Leaf: ??0CEngineInternalPrimitiveMorphedAnimatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9940, 237 bytes (plain `ret`); vtable 0x012A7C04 (after the inlined
// CEngineInternalPrimitiveAnimatedMesh constructor's 0x012A79B4).
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the vtable store is
// CEngineInternalPrimitiveMorphedAnimatedMesh's (rtti-vtables.tsv), Morph is its Ego_r.pdb member.
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long) @ 0x00B8FF00, CBaseClass ctor
// @ 0x0099A2D0 (x5), malloc @ 0x00BFEA0E (the cache map's header node), CEngineInternalPrimitiveMorphInfo ctor @ 0x00BAA250.
// Layout: Morph (CEngineInternalPrimitiveMorphInfo) +0x128 (PDB +0x12c less the map's 4 bytes); the rest as 0x00BD92E0.
// Shape: as CEngineInternalPrimitiveAnimatedMesh's own constructor 0x00BD92E0 (same TU model) through its inline (type, flags)
// constructor; the derived vtable store and the out-of-line member constructor follow.
// Class table kit (C_PRIMTAB_3): the row-local models are replaced by the shared headers with the class's whole virtual table; the constructor's full PDB
//   name stands in FableWin.pdb only (one PDB), and so does the protected (type, mask) constructor it expands.
// Option S thin row: retail has this constructor and the factory 0x00BD6DF0 in one object, engine_primitive_manager_animated_meshes.obj (FableWin.pdb), and expands it there;
//   nothing in Fable.exe calls or names this address. The factory's unit defines it with the inline keyword and emits it as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEnginePrimitiveManagerAnimatedMeshesBase_CreateInternalPrimitive_00bd6df0.cpp"
