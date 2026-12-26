// CEngineInternalPrimitiveAnimatedMesh::~CEngineInternalPrimitiveAnimatedMesh() -- compiler-generated destructor: frees the bone-scaling cache map, destroys the orientation/position/animation interpolators, then the mesh base
// Leaf: ??1CEngineInternalPrimitiveAnimatedMesh@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD9250, 113 bytes, ends in a tail jump to the base destructor.
// Identity: NOT LTextSymbol::~LTextSymbol (propagated label). It is called by the scalar deleting destructors 0x00BD94C0
// (slot 0 of CEngineInternalPrimitiveAnimatedMesh's vtable 0x012A79B4), 0x00BD96F0 (CEngineInternalPrimitive2DAnimatedMesh,
// 0x012A7A44) and 0x00BD9920 (CEngineInternalPrimitiveAnimatedMeshFromFile, 0x012A7B74) -- the derived classes add no
// destructible members, so their generated destructors are empty and VC7.1 calls this one from their ??_G. It is the class's own.
// Callees: the _Rb_tree::_M_erase of map<unsigned long, CArray<C3DVector>> @ 0x00BD8A10, free @ 0x00BFEA14,
// CBaseClass::~CBaseClass @ 0x0099A2E0 (the two novtable interpolators), C3DAnimationInterpolator::~C3DAnimationInterpolator
// @ 0x004C2E90, CEngineInternalPrimitiveMeshBase::~CEngineInternalPrimitiveMeshBase @ 0x00BEBC50 (tail jump).
// Layout: Ego_r.pdb CEngineInternalPrimitiveAnimatedMesh: base CEngineInternalPrimitiveMeshBase 0x70, Anim +0x70
// (C3DAnimationInterpolator), WorldPos +0x84 (C3DPositionInterpolator), Orientation +0xA0 (C3DOrientationInterpolator),
// Cache +0xD4 (CCache: map BoneScalings, 12-byte STLport map in retail), RenderInfo after it (nothing to destroy).
// Compiler-generated destructor (EXTRA_RULES 2026-12-19), four conditions: (1) Ego_r.pdb and FableWin.pdb both flag ~CEngineInternalPrimitiveAnimatedMesh compgen=1; (2) the body stores no table;
//   (3) the class declares no destructor and the compiler's own equals retail; (4) the PDB spelling, called by slot 0 of the class's table 0x012A79B4 (0x00BD94C0).
// Option S thin row: the unit of 0x00BD92E0 (its factory, 0x00BD6DF0) constructs the class of engine/CEngineInternalPrimitiveAnimatedMesh.h and emits this destructor
//   as a pick-any COMDAT with retail's bytes (113); it is included below with no code of its own.
// Shape: no vtable store -- the destructor is compiler-generated (declared by no class in the chain below the base), emitted
// out of line for the deleting destructor that the inline-constructor factory pulls in; members destroyed in reverse order.
#include "../src/compiled/00/bd/CEnginePrimitiveManagerAnimatedMeshesBase_CreateInternalPrimitive_00bd6df0.cpp"
