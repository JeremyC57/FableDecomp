// CTCParamsBase::CTCParamsBase() -- the compiler-generated default constructor: base CBaseClassNonCopyable() then this class's vtable
// Leaf: ??0CTCParamsBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069EE90, oracle length 18 bytes; no reference in the image (an unreferenced pick-any copy,
//   /OPT:NOREF). Retail bytes: push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0 ;
//   mov dword ptr [esi],offset CTCParamsBase::`vftable' (0x0125C810, the store at 0x0069EE9A) ; mov eax,esi ; pop esi ; ret
// Identity: FableWin.pdb ??0CTCParamsBase@@QAE@XZ (tcd_particle_emitter.obj proc 13; one PDB name set), its vftable store (RTTI
//   .?AVCTCParamsBase@@, 0x0125C810). Both PDBs' type records mark CTCParamsBase() "public compiler-generated", so the row no longer defines
//   it out of line (was: a user-written NODUPLICATES definition on a row-local model, which clashed with the pick-any copies of every TU that
//   constructs the class; PLAN3 N1 round 4, kit N1_TCP).
// TU: Option S thin row of 0x0069F2B0 CCreatureAction_UseObject::FinishAction, whose unit (shared engine/CTCParamsPhysicsBase.h) emits the
//   pick-any copies ??0CTCParamsBase, ??1CTCParamsBase, ??1CTCParamsPhysicsBase, ??_GCTCParamsBase in retail's order 0x0069EE90 /
//   0x0069EEB0 / 0x0069EEC0 / 0x0069EED0 (a witness of the run; retail's own emitter of the run is that creature_action_use unit or a
//   neighbour of it). Included below with no code of its own.
#include "../src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp"
