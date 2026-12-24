// std::__linear_insert over std::pair<unsigned long, C3DVector> -- insert the value at the front (moving the range up) or by the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0U10@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076AAE0, 105 bytes, __fastcall. Caller: 0x0076AEC0. Callees: __copy_backward 0x00768B30, __unguarded_linear_insert 0x00769420.
// Name: STLport 4.6 _algo.c with the element and compare types that the landed callers of the sort bind (CParticleUpdateParameters::CParticleUpdateCCompareVector).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, C3DVector> TElem;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> TLess;
template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);
