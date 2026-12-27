// CEngineInternalPrimitiveAnimatedMesh::CEngineInternalPrimitiveAnimatedMesh() -- primitive base (type 9, flags 0xa), the mesh base's cleared pointers and theme channel, the animation / position / orientation interpolators, an empty cache map and a render info with no bone transforms and frame -1
// Leaf: ??0CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD92E0, 220 bytes (plain `ret`); vtable 0x012A79B4.
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the vtable store is
// CEngineInternalPrimitiveAnimatedMesh's (rtti-vtables.tsv) and the members are its Ego_r.pdb members.
// Callees: CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long) @ 0x00B8FF00, CBaseClass ctor
// @ 0x0099A2D0 (five interpolator / blend-state bases: vtables 0x01239840, 0x01239838 x2, 0x0123981C, 0x01239824), malloc
// @ 0x00BFEA0E (the cache map's 0x20-byte header node).
// Layout (retail; Ego_r.pdb with the 12-byte STLport map): CEngineInternalPrimitiveMeshBase (novtable) +0x48..+0x6f, Anim +0x70,
// WorldPos +0x84, Orientation +0xa0, Cache +0xd4, RenderInfo +0xe0 (BoneTransforms +0x120, RenderFrame +0x124).
// Shape: the mesh base's stores precede the derived vtable store (an inline __declspec(novtable) intermediate base); each
// interpolator is CBaseClass + vtable + members; the map is the STLport _Rb_tree_base header allocation then
// _M_empty_initialize re-reading the header after each store; the render info's two words come last.
// Class table kit (C_PRIMTAB_3): the row-local models are replaced by the shared headers with the class's whole virtual table; the constructor's full PDB
//   name stands in FableWin.pdb only (one PDB).
// Option S thin row: retail has this constructor and the factory 0x00BD6DF0 in one object, engine_primitive_manager_animated_meshes.obj (FableWin.pdb), and expands it there;
//   nothing in Fable.exe calls or names this address. The factory's unit defines it with the inline keyword and emits it as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEnginePrimitiveManagerAnimatedMeshesBase_CreateInternalPrimitive_00bd6df0.cpp"
