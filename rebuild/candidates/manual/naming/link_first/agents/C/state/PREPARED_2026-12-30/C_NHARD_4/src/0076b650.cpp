// void std::sort_heap<std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>>(std::pair<unsigned long, NParticleEngine::CParticleUpdat
// Leaf: ??$sort_heap@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076B650, length 171 bytes (+ int3 padding), `ret 4` (first/last in ecx/edx,
//   the empty comparator on the stack -- the SGI algorithm TUs are /Gr).
// Identity: the element is 16 bytes (`and eax,-10h ; cmp eax,10h`) = { unsigned long ; CParticleUpdateParamDesc<unsigned
//   long,unsigned long> } (Ego_r.pdb: descriptor 12 bytes, vptr +0, Callback +4, Index +8; vtable 0x0125FEE4), the element
//   model of the landed __pop_heap_aux 0x0076AC70 and __adjust_heap 0x0076A4E0 of the same instantiation. The catalog label
//   `_Sort_heap<..., CParticleUpdateParameters<ul,ul>::CParticleUpdateCCompareParamDesc<ul> >` names the comparator; the
//   function is the STLport sort_heap.
// Callees: __adjust_heap @ 0x0076A4E0 (landed; ecx first, edx hole, then len, the 16-byte value and the comparator, `ret 18h`),
//   CBaseClass::~CBaseClass @ 0x0099A2E0 (destroys the T(*(last - 1)) temporary).
// Shape: `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap, __pop_heap_aux and __pop_heap all inline: the
//   temporary is the 16-byte frame local (vptr immediate stored by the implicit copy ctor), the root goes to the back slot by
//   the implicit pair assignment (three dwords, no vptr), the __adjust_heap value is built in the argument area by STLport's
//   explicit pair copy constructor; `last - 1 - first` is kept as `-12 - first + esi` with esi = &(last - 1)->Index.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template void __fastcall std::sort_heap(std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>);
