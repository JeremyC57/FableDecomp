// std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(size_type n, const T& x) -- STLport 4.6 _vector.h
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656F6D, 51 bytes, `ret 8`. Callees: erase(first, last) 0x00656202, _M_fill_insert 0x006568F2; both are the
//   landed vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > members, which decide the element type (8 bytes).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)
namespace NParticleEngine { class CParticleEmitter; }
template void std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(
    std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::size_type, const CIntelligentPointer<NParticleEngine::CParticleEmitter>&);
