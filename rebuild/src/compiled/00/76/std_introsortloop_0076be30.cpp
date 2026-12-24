// std::__introsort_loop over std::pair<unsigned long, C3DVector> -- STLport's introsort loop for the particle vector parameters
// Leaf: ??$__introsort_loop@PAU?$pair@KVC3DVector@@@std@@U12@HV?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@00HV?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076BE30, 210 bytes, __fastcall, `ret 0Ch`. Callers: std::sort 0x0076C000 and itself.
// Callees: __unguarded_partition 0x00769AC0, __partial_sort 0x0076B530.
// Name: STLport 4.6 _algo.c; the compare type is the class CParticleUpdateCCompareVector of the shared header.
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::__introsort_loop(TElem*, TElem*, TElem*, int, TLess);
