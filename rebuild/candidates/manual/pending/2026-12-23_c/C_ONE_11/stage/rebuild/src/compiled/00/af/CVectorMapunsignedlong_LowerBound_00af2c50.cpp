// Leaf: ?LowerBound@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QBEPBU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@ABK@Z
// public: std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> const * __thiscall CVectorMap<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CP
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF2C50; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > const * CVectorMap<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long> >::LowerBound(unsigned long const &) const;
