// std::vector<CHeroMarriageInfo>::_M_insert_overflow(..) -- the growth path: a new block, the old marriages and the new ones copied into it
// Leaf: ?_M_insert_overflow@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEXPAVCHeroMarriageInfo@@ABV3@ABU__false_type@2@I_N@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0058044A, 182 bytes.
// Callees: allocate 0x0057EFF0, std::__uninitialized_copy 0x0057F24E, the copy constructor 0x0057A3A2, std::__uninitialized_fill_n 0x0057F2D1.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)

template <> CHeroMarriageInfo* std::allocator<CHeroMarriageInfo>::allocate(unsigned int, const void*);
template void std::vector<CHeroMarriageInfo>::_M_insert_overflow(CHeroMarriageInfo*, const CHeroMarriageInfo&, const std::__false_type&, unsigned int, bool);
