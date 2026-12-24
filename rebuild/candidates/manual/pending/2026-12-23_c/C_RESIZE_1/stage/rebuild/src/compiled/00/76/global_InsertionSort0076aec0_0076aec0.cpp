// std::__insertion_sort over std::pair<unsigned long, C3DVector> -- insertion sort of a short range
// Leaf: ??$__insertion_sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076AEC0, 79 bytes, __fastcall, `ret 4`. Callers: the final insertion sort expanded in 0x0076C000. Callee: __linear_insert 0x0076AAE0.
// Name: STLport 4.6 _algo.c with the element and compare types that the landed callers of the sort bind (CParticleUpdateParameters::CParticleUpdateCCompareVector).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
