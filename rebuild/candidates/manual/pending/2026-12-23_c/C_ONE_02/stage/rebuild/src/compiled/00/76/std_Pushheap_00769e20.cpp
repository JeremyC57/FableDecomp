// void std::__push_heap<std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, int, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>>, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>:
// Leaf: ??$__push_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@HU12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@HHU10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x00769E20, 128 bytes (/O2). Callee: 0x0099A2E0 (the CBase-style base destructor
// that only restores the base vtable) on the by-value argument's descriptor.
// Shape: STLport `__push_heap` (`hole > top` test, rotated loop) over a 16-byte element with an
// UNSIGNED key compare (`cmp [edi],ebp ; jae`). The element copy skips the word at +4: the pair's
// second member is polymorphic (Ego_r.pdb CParticleUpdateParamDesc<ul,ul>, 12 bytes: vptr +0,
// Callback +4, Index +8) and the implicit operator= never assigns a vptr. The callee destroys its
// by-value argument at the end: the descriptor declares no destructor, so its compiler-generated one
// drops the vtable reset and just calls the base destructor (0x0099A2E0) on `val.second` (`lea
// ecx,[esp+18h]`). `ret 18h` = top + 16-byte pair + 4-byte empty comparator. The propagated label
// pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> is wrong: this body sits beside
// 0x00769EA0 (the landed __copy_backward over the same 16-byte particle-desc pairs).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template void __fastcall std::__push_heap(std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, int, int, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>);
