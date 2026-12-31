// std::__uninitialized_copy(CCountedPointer<NParticleEngine::CParticleSystem>* first, last, result, const __false_type&) -- the copy loop of the vector growth 0x00AF0FA0
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00AF0A60, `ret 8`: __fastcall, first ecx, last edx, result and the empty tag on the stack.
// Element type: retail's callers are vector<CCountedPointer<CParticleSystem> >::reserve 0x00AF0EF0 and _M_insert_overflow 0x00AF0FA0, both called by
// CParticleEmitter functions only.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NParticleEngine { class CParticleSystem; }
namespace std {
typedef CCountedPointer<NParticleEngine::CParticleSystem> _Elem;
template _Elem* __fastcall __uninitialized_copy(_Elem*, _Elem*, _Elem*, const __false_type&);
}
