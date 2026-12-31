// Leaf: ??$__uninitialized_fill_n@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@IV1@@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF0AA0, 46 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// std::__uninitialized_fill_n over CCountedPointer<NParticleEngine::CParticleSystem>: STLport 4.6 _uninitialized.h, instantiated from stlport/fable_containers.h. The caller is the growth of that vector, 0x00AF0FA0.
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CParticleSystem; }

typedef CCountedPointer<NParticleEngine::CParticleSystem> TSystemPointer;
template TSystemPointer* std::__uninitialized_fill_n<TSystemPointer*, unsigned int, TSystemPointer>(TSystemPointer*, unsigned int, const TSystemPointer&, const std::__false_type&);
