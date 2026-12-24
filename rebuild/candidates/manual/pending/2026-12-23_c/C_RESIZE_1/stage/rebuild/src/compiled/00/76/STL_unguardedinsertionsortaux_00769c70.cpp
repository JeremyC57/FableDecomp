// std::__unguarded_insertion_sort_aux over std::pair<unsigned long, C3DVector> -- the unguarded tail of the final insertion sort
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@00V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00769C70, 64 bytes, __fastcall, `ret 8`. Callers: the final insertion sort expanded in 0x0076C000. Callee: __unguarded_linear_insert 0x00769420.
// Name: STLport 4.6 _algo.c with the element and compare types that the landed callers of the sort bind (CParticleUpdateParameters::CParticleUpdateCCompareVector).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::__unguarded_insertion_sort_aux(TElem*, TElem*, TElem*, TLess);
