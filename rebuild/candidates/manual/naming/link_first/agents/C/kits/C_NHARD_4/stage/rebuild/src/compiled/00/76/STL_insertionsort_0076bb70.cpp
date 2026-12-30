// void std::__insertion_sort<std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>>(std::pair<unsigned long, NParticleEngine::CPartic
// Leaf: ??$__insertion_sort@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076BB70, 80 bytes.
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x0076B5D0 __linear_insert(first, last, value, comp) (manifest "Vector_Insert_ParticleUpdateParam_Backward";
// only this body calls it; it destroys its by-value parameter with CBaseClass::~CBaseClass @ 0x0099A2E0).
// Element: the vtable stored at +4 of the argument copy, 0x0125FEE4, is NParticleEngine::CParticleUpdateParamDesc's
// (rtti-vtables.tsv); Ego_r.pdb gives CParticleUpdateParamDesc<unsigned long,unsigned long> 0x0C bytes = vptr +0,
// Callback +4, Index +8 -- the same model as the landed sibling heap 0x0076A4E0.
// Label: catalogued as `_Insertion_sort1<pair<long,long>*, CKeyPairCompareLess<long,long> >` (propagated); the code is
// STLport's `__insertion_sort`.
// Shape: STLport's explicit pair copy constructor builds the by-value `*i` in the argument area (`sub esp,10h ; mov
// eax,esp`): the key, the descriptor's vtable immediate (its implicit copy constructor) and its two members, read
// through a second induction pointer (`lea edi,[esi+0Ch]`, `[edi-4]`, `[edi]`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template void __fastcall std::__insertion_sort(std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> >*, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long>);
