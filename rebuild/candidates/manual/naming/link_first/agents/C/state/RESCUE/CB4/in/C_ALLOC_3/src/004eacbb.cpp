// std::vector<CPrizeScoreDef>::_M_allocate_and_copy<const CPrizeScoreDef*>(size_t, const CPrizeScoreDef*, const CPrizeScoreDef*) -- STLport 4.6 _vector.h
// Leaf: ??$_M_allocate_and_copy@PBVCPrizeScoreDef@@@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@IAEPAVCPrizeScoreDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EACBB, 71 bytes, `ret 0Ch`; size TU. Called by vector<CPrizeScoreDef>::operator= 0x004EAAD0.
// Callees: malloc 0x00BFEA0E and _Construct 0x004EAC30 per element. The member template with an iterator argument, as the landed 0x0046F020.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
#include "engine/CPrizeScoreDef.h"
#pragma optimize("s", on)
template CPrizeScoreDef* std::vector<CPrizeScoreDef>::_M_allocate_and_copy(unsigned int, const CPrizeScoreDef*, const CPrizeScoreDef*);
