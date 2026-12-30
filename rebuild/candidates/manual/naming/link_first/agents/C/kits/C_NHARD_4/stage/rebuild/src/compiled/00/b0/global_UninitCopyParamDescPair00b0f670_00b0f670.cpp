// Leaf: ??$__uninitialized_copy@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@PAU12@@std@@YIPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@PAU10@00ABU__false_type@0@@Z
// std::__uninitialized_copy(std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B0F670, length 64 bytes, `ret 8`.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > Element;
template Element* __fastcall std::__uninitialized_copy(Element*, Element*, Element*, const std::__false_type&);
