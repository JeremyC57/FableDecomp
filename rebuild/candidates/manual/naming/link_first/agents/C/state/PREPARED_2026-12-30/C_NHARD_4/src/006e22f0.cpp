// std::vector<pair<unsigned long, CParticleUpdateParamDesc<unsigned long, unsigned long> > >::operator=(const vector& x) -- STLport copy assignment of the particle update-parameter map's vector (16-byte {key, CParticleUpdateParamDesc} entries): reallocate and copy-construct when x outgrows the capacity, else assign over the live prefix (destroying the surplus) or assign the prefix and copy-construct the tail
// Leaf: ??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E22F0, 255 bytes, thiscall, `ret 4`.
// Identity (sweep2, 2026-10-25): the landed NParticleEngine::CParticleUpdateParameters::operator= 0x006E2570 assigns
//   UpdateParams (+0x14, Ego_r CVectorMap<unsigned long, CParticleUpdateParamDesc<unsigned long,unsigned long>, ...>)
//   through this call; CParticleEmitter::SetUpdateParameters 0x00AF0610 and CParticleSystem::Update 0x00AF59A0 call
//   it the same way. The element helpers copy a key dword, store the CParticleUpdateParamDesc vptr 0x0125FEE4 and
//   copy Callback/Index (__uninitialized_copy 0x006E1F80), and destroy through ~CBaseClass 0x0099A2E0 (_Destroy
//   0x006E2200): Ego_r.pdb CParticleUpdateParamDesc<ulong,ulong> = {vptr, Callback*, ulong Index}, 12 bytes. Ego_r.pdb
//   name set: ??4?$vector@U?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@V?$allocator@...@std@@QAEAAV01@ABV01@@Z.
//   The landed name CCombatWheel_InsertAnimStates was propagated; the model was a nested VectorAssignment_006e22f0::std
//   over `unsigned[4]` (owner 2026-10-25: top-level std).
// Callees: __uninitialized_copy @ 0x006E1F80, __copy_ptrs @ 0x006E1F40, _Destroy @ 0x006E2200, _M_clear @ 0x006E2230, malloc @ 0x00BFEA0E.
// Shape: STLport 4.6 vector::operator= over a class element: _M_allocate_and_copy is expanded, __copy_ptrs, __uninitialized_copy, _Destroy and
//   _M_clear are calls.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > CKeyedDesc;
template std::vector<CKeyedDesc>& std::vector<CKeyedDesc>::operator=(const std::vector<CKeyedDesc>&);
