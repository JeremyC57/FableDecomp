// std::__copy(first, last, result, const random_access_iterator_tag&, int*) over CCountedPointer<NParticleEngine::CParticleSystem>.
// Leaf: ??$__copy@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF0D00, __fastcall, `ret 0Ch`, /O2. Callers 0x00AEEFE0, 0x00AF0E10.
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NParticleEngine { class CParticleSystem; }
typedef CCountedPointer<NParticleEngine::CParticleSystem> CParticleSystemPtr;
namespace std { template CParticleSystemPtr* FABLE_FASTCALL __copy(CParticleSystemPtr*,CParticleSystemPtr*,CParticleSystemPtr*,const random_access_iterator_tag&,int*); }
