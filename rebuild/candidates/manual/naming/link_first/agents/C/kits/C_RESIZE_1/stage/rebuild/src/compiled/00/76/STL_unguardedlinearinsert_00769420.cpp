// std::__unguarded_linear_insert over std::pair<unsigned long, C3DVector> -- move the value down to its place; the caller guarantees a smaller element before it
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@U10@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00769420, 80 bytes, __fastcall, `ret 14h`. Callers: __linear_insert 0x0076AAE0 and __unguarded_insertion_sort_aux 0x00769C70.
// Name: STLport 4.6 _algo.c with the element and compare types that the landed callers of the sort bind (CParticleUpdateParameters::CParticleUpdateCCompareVector).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::__unguarded_linear_insert(TElem*, TElem, TLess);
