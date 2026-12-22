// NParticleEngine::CParticleEmitterManager::CreateEmitter(long, const C3DVector&, bool, const CRightHandedSet&) -- fetch the emitter template; if it may spawn here and is not a 2D emitter, clone it into the active list and place it (position and orientation interpolators from/to the same value); null when anything fails
// Leaf: ?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z
// Naming (NF173, 2026-11-20): q11967: own leaf respelled to Ego_r.pdb 0x00AAF9C0 / FableWin.pdb 0x02EF5EF0 (class in NParticleEngine, third
//   argument bool): the existing local CParticleEmitterManager model moves into NParticleEngine in place and takes the bool; the callee
//   GetEmitterTemplate 0x00AE89E0 gets its Ego_r.pdb bool second parameter in the local CParticleEmitterDatabase model (in place; it now binds
//   the J_N spelling 0x00AEB850 already binds; the class there stays the pre-existing non-namespaced stand-in). Measured: bool flag with the
//   long GetEmitterTemplate parameter DIFFER(193v192) (a widening), both bool RELOCATION_MATCH.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEB6D0, length 192 bytes (`ret 10h`).
// Callees: CParticleEmitterDatabase::GetEmitterTemplate @ 0x00AE89E0 on the static counted pointer 0x013D2E14,
//          CParticleEmitter::ShouldSpawn @ 0x00AECF90, DatabaseClone @ 0x00AF0650, SetPosition @ 0x00AEDDC0,
//          SetOrientation @ 0x00AEDE60, CCountedPointer<CParticleEmitter>(CParticleEmitter*) @ 0x00AE9450 and its destructor
//          @ 0x00AE94A0 (labels propagated), CParticleEmitterList::Insert @ 0x00AEB060, C3DPositionInterpolator ctor
//          @ 0x006AF570, C3DOrientationInterpolator ctor @ 0x005508D0, ~CBaseClass @ 0x0099A2E0 (each temporary).
// Shape: the manager starts with its CParticleEmitterList, so Insert takes `this`; the clone is held in a counted-
// pointer local (out-of-line ctor/dtor) that only lives inside the spawn test; the template flag is forwarded
// unchanged (a bool, as Ego_r.pdb spells GetEmitterTemplate(long, bool)).
// The three tests are one && chain (nested ifs duplicate the null-template epilogue). The counted pointer's ctor/dtor
// and Insert have same-TU read-only stand-in bodies, so the local does not escape: the clone is read through
// operator-> after the position interpolator temporary is built and kept in esi for both setters and the result.
// TU: this function is one of the functions of the row 0x00AEB060 unit, included below with no code of its own (Option S thin row).
#include "../src/compiled/00/ae/NParticleEngineCParticleEmitterList_Insert_00aeb060.cpp"
