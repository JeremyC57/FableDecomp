// CVectorMap<unsigned long, C3DVector, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long >::CParticleUpdateCCompareVector<unsigned long > >::Update()
// Leaf: ?Update@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076C360
// Name: CParticleUpdateParameters<unsigned long,unsigned long>::Update 0076c750 sorts the member at +4 (VectorParams) with it; the sort it calls works on elements of that size; FableWin instance (one PDB set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, C3DVector, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long >::CParticleUpdateCCompareVector<unsigned long > >::Update();
