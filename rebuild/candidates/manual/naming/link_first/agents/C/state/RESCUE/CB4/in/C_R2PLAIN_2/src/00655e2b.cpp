// std::__copy_backward_ptrs<CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*> (thunk to std::__copy_backward<CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, int>, 0x00655855)
// Leaf: ??$__copy_backward_ptrs@PAV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@PAV1@@std@@YIPAV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@PAV1@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_backward_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30      // the __copy helpers as __fastcall COMDATs
#include "stlport/fable_containers.h"

namespace std {
template <> CIntelligentPointer<NParticleEngine::CParticleEmitter>* FABLE_FASTCALL __copy_backward<CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, int>(CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, const random_access_iterator_tag&, int*);
template CIntelligentPointer<NParticleEngine::CParticleEmitter>* FABLE_FASTCALL __copy_backward_ptrs<CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*>(CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, CIntelligentPointer<NParticleEngine::CParticleEmitter>*, const __false_type&);
}
