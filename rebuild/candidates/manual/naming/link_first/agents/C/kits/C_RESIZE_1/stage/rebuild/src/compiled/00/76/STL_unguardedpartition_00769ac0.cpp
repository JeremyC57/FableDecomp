// std::__unguarded_partition over std::pair<unsigned long, C3DVector> -- Hoare partition around the pivot's key; returns the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIPAU?$pair@KVC3DVector@@@0@PAU10@0U10@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00769AC0, 140 bytes, __fastcall, `ret 14h`. Only caller: 0x0076BE30 (__introsort_loop of the same sort).
// Name: STLport 4.6 _algo.c with the element and compare types of the sort's landed callers (0x0076C750).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template TElem* __fastcall std::__unguarded_partition(TElem*, TElem*, TElem, TLess);
