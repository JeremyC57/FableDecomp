// std::uninitialized_fill_n(CPrimitiveIterator* first, unsigned int n, const CPrimitiveIterator& x) -- placement copy-construct n copies of an 8-byte {byte, long} pair at first, return the advanced pointer
// Leaf: ??$uninitialized_fill_n@PAVCPrimitiveIterator@CEngineInternalPrimitiveParticleGroup@@IV12@@std@@YIPAVCPrimitiveIterator@CEngineInternalPrimitiveParticleGroup@@PAV12@IABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBD580, 40 bytes, __fastcall (first ecx, n edx), `ret 4` (the value reference).
// Caller: the vector<pair> `_M_fill_insert` helper 0x00BBD950 (the "fewer elements after the position" arm), whose
//   neighbours are the landed __uninitialized_copy 0x00BBD520 and fill 0x00BBD380 over the same 8-byte pair.
// Identity: catalog `_Fill_n<unsigned_long*,unsigned_int,unsigned_long>` is a propagated Dinkumware spelling; the
//   8-byte element copied as one byte (+0) and one dword (+4) is the pair<bool, long> of 0x00BBD520 (descriptive name).
// Shape: STLport 4.x `uninitialized_fill_n(first, n, x)` with the `__false_type` overload of `__uninitialized_fill_n`
//   inlined: `for (; n > 0; --n, ++cur) _Construct(&*cur, x)` (unsigned n: `test edx,edx ; jbe`), placement-new null
//   test, the advanced pointer returned in eax.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_ORIGINAL_TYPES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

template CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator* __fastcall std::uninitialized_fill_n<CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator*, unsigned int, CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator>(CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator*, unsigned int, const CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator&);
