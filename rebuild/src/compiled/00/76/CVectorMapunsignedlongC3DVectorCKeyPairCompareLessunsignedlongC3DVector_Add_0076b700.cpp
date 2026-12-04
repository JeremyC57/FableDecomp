// Leaf: ?Insert@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QAEXABU?$pair@KVC3DVector@@@std@@@Z
// FableWin 025F2690, the vector parameter map's original nested comparator.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> UpdateParameters;
typedef UpdateParameters::CParticleUpdateCCompareVector<unsigned long> VectorCompare;
typedef CVectorMap<unsigned long,C3DVector,VectorCompare> ParticleVectorMap;
template void ParticleVectorMap::Insert(const ParticleVectorMap::value_type&);