// void std::__unguarded_linear_insert<std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>>, NParticleEngine::CParticleUpdateParameters<unsigned long, unsign
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@U12@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@U10@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00769D00, 77 bytes (+int3 pad to 80), `ret 14h`.
// Callers: 0x0076A3DF (__unguarded_insertion_sort_aux 0x0076A3B0) and 0x0076B631 (__linear_insert 0x0076B5D0).
// Callee: CBaseClass::~CBaseClass 0x0099A2E0 (the by-value val is destroyed by the callee, `lea ecx,[esp+0Ch]`).
// Element: the landed siblings' 16-byte pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<ul,ul> > (0x00769EA0
//   __copy_backward, 0x00769E20 __push_heap, 0x0076A4E0 __adjust_heap, 0x0076BB70 __insertion_sort): the descriptor is
//   polymorphic (vtable 0x0125FEE4 at +4 of the pair), so the implicit operator= skips that word, the implicit copy
//   constructor stores the vtable immediate, and every by-value or local copy is destroyed through the
//   compiler-generated destructor, which only calls CBaseClass::~CBaseClass 0x0099A2E0. Key compares are UNSIGNED.
// Shape: STLport `__unguarded_linear_insert(last, val, comp)`, /Gr (__fastcall: last in ecx; val and the comparator
//   on the stack). The copy loop strength-reduces a second pointer at next + 0xC for the two payload words.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template void __fastcall std::__unguarded_linear_insert(std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>);
