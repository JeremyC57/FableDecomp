// std::__copy_backward for std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> -- STLport 4.6
// Leaf: ??$__copy_backward@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@PAU12@H@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF6E10, length 181 bytes (+ int3 padding).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CComponentInstance.h"
template std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>* __fastcall std::__copy_backward(std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, const std::random_access_iterator_tag&, int*);
