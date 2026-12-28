// std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter>>::resize(size_type n, const CIntelligentPointer<NParticleEngine::CParticleEmitter>& x) -- erase the tail, or insert the missing elements
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656F6D, thiscall, `ret 8`.
// Identity: called by resize(n) 0x00657037 of the same vector.
// Callees: erase(first, last) 0x00656202, _M_fill_insert 0x006568F2.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }

template void std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(size_type, const CIntelligentPointer<NParticleEngine::CParticleEmitter> &);
