// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF0FA0, 218 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy 0x00AF0A60 (twice), __uninitialized_fill_n 0x00AF0AA0,
//   __destroy_aux 0x00AF0D80 (_M_clear's _Destroy), free 0x00BFEA14; the free helpers are __fastcall (/Gr TU), first in ecx,
//   second in edx, the empty __false_type temporary homed in the atend slot.
// std::vector<CCountedPointer<NParticleEngine::CParticleSystem> >::_M_insert_overflow: STLport's growth of the vector, for the list ParticleSystems of CParticleEmitter (AddParticleSystem 0x00AEEF40 calls it).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CParticleSystem; }

typedef CCountedPointer<NParticleEngine::CParticleSystem> TSystemPointer;
template void std::vector<TSystemPointer>::_M_insert_overflow(TSystemPointer*, const TSystemPointer&, const std::__false_type&, unsigned int, bool);
