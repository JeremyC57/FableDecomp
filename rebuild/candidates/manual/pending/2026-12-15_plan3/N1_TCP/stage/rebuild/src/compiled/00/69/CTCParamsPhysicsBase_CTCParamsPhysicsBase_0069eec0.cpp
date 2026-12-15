// CTCParamsPhysicsBase::~CTCParamsPhysicsBase() -- the compiler-generated destructor: C3DVector and CRightHandedSet have none, so only the base chain runs (a forwarder to ~CBaseClassNonCopyable)
// Leaf: ??1CTCParamsPhysicsBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069EEC0, 5 bytes: `jmp 0x0099A300` (~CBaseClassNonCopyable), then int3 padding; no reference in the
//   image (retail keeps unreferenced bodies, /OPT:NOREF). Callers inline it (??_GCTCParamsPhysicsBase 0x006A0730 calls 0x0099A300 directly).
// Identity (PLAN3 N1 round 4, kit N1_TCP; one PDB name set: FableWin): FableWin.pdb ??1CTCParamsPhysicsBase@@UAE@XZ, tcd_particle_emitter.obj
//   proc 15 (19 bytes, calls ~CTCParamsBase), after proc 13 ??0CTCParamsBase and proc 14 ??1CTCParamsBase, before proc 16
//   ??_GCTCParamsBase; retail's run 0x0069EE90 ctor / 0x0069EEB0 / 0x0069EEC0 / 0x0069EED0 ??_G has that order. Ego_r has no proc for
//   it. Both PDBs' type records mark ~CTCParamsPhysicsBase "public virtual compiler-generated".
// TU: Option S thin row of 0x0069F2B0 CCreatureAction_UseObject::FinishAction, whose unit destroys a CTCParamsPhysicsBase by value: VC7.1
//   emits its pick-any copies ??0CTCParamsBase, ??1CTCParamsBase, ??1CTCParamsPhysicsBase, ??_GCTCParamsBase in that order (the second
//   witness of the placement). Included below with no code of its own.
#include "../src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp"
