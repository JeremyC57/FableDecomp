// NParticleEngine::CPSCOrbit::CPSCOrbit() -- construct the particle-system component base, the three default orbit settings
//   (first one enabled), and zero the life timer
// Leaf: ??0CPSCOrbit@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B16EB0. Callee: NParticleEngine::CPSCBase::CPSCBase() 0x00AF2620; vftable
//   0x012A0374 = NParticleEngine::CPSCOrbit.
// Layout: engine/NParticleEngine_CPSCOrbit.h (both PDBs; retail offsets equal the PDB): CentreParam +0x0c, Orbits (3 x 0x30) +0x10,
//   OrbitStates (3 x 0x44, not initialised) +0xa0, LifeTimer +0x16c, LifeTimeSecs +0x170.
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR                          // no destructor of its own between here and ~CBaseClassNonCopyable
#define FABLE_RETAIL_CPSCBASE_CTOR
#include "engine/NParticleEngine_CPSCOrbit.h"

namespace NParticleEngine {
CPSCOrbit::CPSCOrbit() { Orbits[0].Enabled = true; LifeTimer = 0; }
}
