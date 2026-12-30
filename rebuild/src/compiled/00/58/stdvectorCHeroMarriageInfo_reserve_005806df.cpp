// std::vector<CHeroMarriageInfo>::reserve(unsigned int n) -- room for at least n marriages
// Leaf: ?reserve@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXI@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x005806DF, 123 bytes.
// Callees: _M_allocate_and_copy 0x0057F8A7, allocate 0x0057EFF0.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template <> CHeroMarriageInfo* std::allocator<CHeroMarriageInfo>::allocate(unsigned int, const void*);
template void std::vector<CHeroMarriageInfo>::reserve(unsigned int);
