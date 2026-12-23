// std::vector<CReverbEnvironmentEntry>::_M_allocate_and_copy(size_type n, const CReverbEnvironmentEntry* first, const CReverbEnvironmentEntry* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBVCReverbEnvironmentEntry@@@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@IAEPAVCReverbEnvironmentEntry@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00461136, length 68 bytes, `ret 0Ch` (thiscall: n, first, last).
// Identity (proven): its one caller is the operator= of the same vector, 0x00461017, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0).
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CSoundDef.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundDef.h"
template CReverbEnvironmentEntry* std::vector<CReverbEnvironmentEntry>::_M_allocate_and_copy<const CReverbEnvironmentEntry*>(unsigned int, const CReverbEnvironmentEntry*, const CReverbEnvironmentEntry*);
