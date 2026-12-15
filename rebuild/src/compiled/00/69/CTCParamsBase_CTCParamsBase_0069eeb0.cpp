// CTCParamsBase::~CTCParamsBase() -- the compiler-generated destructor: the base ~CBaseClassNonCopyable (a forwarder)
// Leaf: ??1CTCParamsBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069EEB0, 5 bytes: `jmp 0x0099A300` (~CBaseClassNonCopyable), then int3 padding; no reference in the
//   image (retail keeps unreferenced bodies, /OPT:NOREF). Callers inline it (0x0069EED0's ??_G calls 0x0099A300 directly).
// Identity (PLAN3 N1 round 4, kit N1_TCP; one PDB name set: FableWin): FableWin.pdb ??1CTCParamsBase@@UAE@XZ, tcd_particle_emitter.obj
//   proc 14 (19 bytes, calls ~CBaseClassNonCopyable), between proc 13 ??0CTCParamsBase and proc 15 ??1CTCParamsPhysicsBase, then proc 16
//   ??_GCTCParamsBase; retail's run 0x0069EE90 ctor / 0x0069EEB0 / 0x0069EEC0 / 0x0069EED0 ??_G has that order. Ego_r has no proc for
//   it. Both PDBs' type records mark ~CTCParamsBase "public virtual compiler-generated".
// TU: Option S thin row of 0x0069F2B0 CCreatureAction_UseObject::FinishAction, whose unit destroys a CTCParamsPhysicsBase by value: VC7.1
//   emits its pick-any copies ??0CTCParamsBase, ??1CTCParamsBase, ??1CTCParamsPhysicsBase, ??_GCTCParamsBase in that order (the second
//   witness of the placement). Included below with no code of its own.
#include "../src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp"
