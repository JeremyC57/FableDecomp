// CVectorMap<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long >, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long >::CParticleUpdateCCompareParamDesc<unsigned long > >::Update()
// Leaf: ?Update@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076C6B0
// Name: the same Update sorts the member at +0x14 (UpdateParams) with it; the sort it calls works on elements of that size; FableWin instance (one PDB set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long >, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long >::CParticleUpdateCCompareParamDesc<unsigned long > >::Update();
