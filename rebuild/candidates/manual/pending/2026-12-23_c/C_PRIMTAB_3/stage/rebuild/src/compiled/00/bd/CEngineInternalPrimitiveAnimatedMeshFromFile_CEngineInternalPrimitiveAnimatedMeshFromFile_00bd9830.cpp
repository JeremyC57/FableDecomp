// CEngineInternalPrimitiveAnimatedMeshFromFile::CEngineInternalPrimitiveAnimatedMeshFromFile() -- the animated-mesh primitive built as type 0xd with flags 8, then this class's vtable
// Leaf: ??0CEngineInternalPrimitiveAnimatedMeshFromFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9830, 234 bytes (plain `ret`); vtable 0x012A7B74 (stored last, after the
// inlined CEngineInternalPrimitiveAnimatedMesh constructor's 0x012A79B4).
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the final vtable store is
// CEngineInternalPrimitiveAnimatedMeshFromFile's (rtti-vtables.tsv; Ego_r.pdb: no members of its own, 300 bytes).
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long) @ 0x00B8FF00, CBaseClass ctor
// @ 0x0099A2D0 (x5), malloc @ 0x00BFEA0E (the cache map's header node).
// Layout and shape: as CEngineInternalPrimitiveAnimatedMesh's own constructor 0x00BD92E0 (same TU model), here through its
// inline (type, flags) constructor.
// Class table kit (C_PRIMTAB_3): the row-local models are replaced by the shared headers with the class's whole virtual table; the constructor's full PDB
//   name stands in FableWin.pdb only (one PDB), and so does the protected (type, mask) constructor it expands.
// Option S thin row: retail has this constructor and the factory 0x00BD6DF0 in one object, engine_primitive_manager_animated_meshes.obj (FableWin.pdb), and expands it there;
//   nothing in Fable.exe calls or names this address. The factory's unit defines it with the inline keyword and emits it as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEnginePrimitiveManagerAnimatedMeshesBase_CreateInternalPrimitive_00bd6df0.cpp"
