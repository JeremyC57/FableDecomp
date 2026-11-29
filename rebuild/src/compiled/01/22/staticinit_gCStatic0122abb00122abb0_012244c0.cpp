// NParticleEngine::`dynamic initializer for 'PEmitterManager'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x0122ABB0 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x012244C0, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF503, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x0122ABB0 (NParticleEngine::`dynamic atexit destructor for 'PEmitterManager'') is graded as the thin row
//   01/22/global_Release013d2e1c_0122abb0.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013D2E1C; its spelling there is ?PEmitterManager@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterManager@NParticleEngine@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'NParticleEngine::PEmitterManager' in particle_engine.obj.
//   Was the stand-in CStatic_0122abb0 / g_CStatic_0122abb0_0122abb0 (a descriptive static whose destructor was left undefined).
#include "engine/CCountedPointer.h"

namespace NParticleEngine {
class CParticleEmitterManager;
CCountedPointer<CParticleEmitterManager> PEmitterManager;
}   // 0x013D2E1C
