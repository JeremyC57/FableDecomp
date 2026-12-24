// std::sort over std::pair<unsigned long, C3DVector> -- sort of the particle vector parameters (VectorParams)
// Leaf: ??$sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076C000, 115 bytes, __fastcall. Callers: CParticleUpdateParameters<unsigned long, unsigned long>::Update 0x0076C750 and others. Callees: __introsort_loop 0x0076BE30, __insertion_sort 0x0076AEC0, __unguarded_insertion_sort_aux 0x00769C70.
// Name: STLport 4.6 _algo.c with the element and compare types that the landed callers of the sort bind (CParticleUpdateParameters::CParticleUpdateCCompareVector).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::sort(TElem*, TElem*, TLess);
