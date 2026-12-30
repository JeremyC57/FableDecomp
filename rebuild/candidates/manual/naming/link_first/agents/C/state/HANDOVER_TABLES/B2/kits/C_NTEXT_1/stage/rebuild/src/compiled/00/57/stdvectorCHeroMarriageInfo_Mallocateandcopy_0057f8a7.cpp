// std::vector<CHeroMarriageInfo>::_M_allocate_and_copy<CHeroMarriageInfo*>(n, first, last) -- a new block of n places with copies of [first, last)
// Leaf: ??$_M_allocate_and_copy@PAVCHeroMarriageInfo@@@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEPAVCHeroMarriageInfo@@IPAV2@0@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0057F8A7, 42 bytes.
// Callees: allocate 0x0057EFF0, std::__uninitialized_copy 0x0057F24E. The caller is reserve 0x005806DF.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template <> CHeroMarriageInfo* std::allocator<CHeroMarriageInfo>::allocate(unsigned int, const void*);
template CHeroMarriageInfo* std::vector<CHeroMarriageInfo>::_M_allocate_and_copy<CHeroMarriageInfo*>(unsigned int, CHeroMarriageInfo*, CHeroMarriageInfo*);
