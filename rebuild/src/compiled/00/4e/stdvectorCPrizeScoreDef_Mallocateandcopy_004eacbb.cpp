// std::vector<CPrizeScoreDef>::_M_allocate_and_copy(unsigned int n, const CPrizeScoreDef* first, const CPrizeScoreDef* last) -- allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBVCPrizeScoreDef@@@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@IAEPAVCPrizeScoreDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EACBB, 71 bytes, thiscall `ret 0Ch`, returns the new block.
// Identity (probable): its _Construct 0x004EAC30 is bound ??$_Construct@VCPrizeScoreDef@@V1@@std@@... (0x30 stride) and its caller is the landed vector<CPrizeScoreDef>::operator= 0x004EAAD0.
// Form: as row 0x004EBEDB (the same template function, other types), shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate expanded in place, as in Fable.exe
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CPrizeScoreDef.h"

template CPrizeScoreDef* std::vector<CPrizeScoreDef>::_M_allocate_and_copy(unsigned int, const CPrizeScoreDef*, const CPrizeScoreDef*);
