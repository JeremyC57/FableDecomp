// NParticleEngine::CParticleEmitter::SetUpdateParameters(const CParticleUpdateParameters<unsigned long, unsigned long>&) -- UpdateParameters =
//   parameters: the implicit CParticleUpdateParameters assignment (VectorParams and UpdateParams: vector operator= out of line, then the Dirty byte)
// Leaf: ?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF0610, length 57 bytes (`ret 4`, no result).
// Callees: vector<pair<unsigned long, C3DVector> >::operator= @ 0x006E2000,
//          vector<pair<unsigned long, CParticleUpdateParamDesc<unsigned long, unsigned long> > >::operator= @ 0x006E22F0.
// Callers: CTCDParticleEmitter::SetEmitterUpdateParameters 0x006E11A0 and CreateParticleWaitingFor 0x006E14E0 (on the emitter).
// Layout: ParticleSystems +0x08, UpdateParameters +0x14 (its maps at +0x18 and +0x28).
// Shape: both CVectorMap assignments are expanded; the last map's destination is formed with `add esi,28h` (`this` is dead after it) and the
//   first map's Dirty store is scheduled after the second call's argument push.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTER_SETUPDATEPARAMETERS
#include "engine/CParticleEmitter.h"

namespace NParticleEngine {
void CParticleEmitter::SetUpdateParameters(const CParticleUpdateParameters<unsigned long, unsigned long>& parameters)
{
    UpdateParameters = parameters;
}
}
