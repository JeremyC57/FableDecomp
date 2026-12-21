// std::__push_heap<pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >*, int, .., CKeyPairCompareLess<..> > -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE9B00, 246 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_PUSHHEAP_1; best evidence, one source): the retail caller(s) 0x00AE9DF0 (std::__adjust_heap, same instance) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00ae9b00@@@FableHeap_00ae9b00@@@FableHeap_00ae9b....
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CParticleEmitter; }

template void __fastcall std::__push_heap<std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >*, int, std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> > >(std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >*, int, int, std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> >);
