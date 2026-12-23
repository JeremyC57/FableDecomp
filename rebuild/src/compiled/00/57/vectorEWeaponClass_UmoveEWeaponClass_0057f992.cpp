#pragma optimize("s", on)
// std::uninitialized_fill_n(CHeroMarriageInfo* first, unsigned int n, const CHeroMarriageInfo& x)
// Leaf: ??$uninitialized_fill_n@PAVCHeroMarriageInfo@@IV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@IABV1@@Z
#pragma optimize("y", off)
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL    // __uninitialized_fill_n 0x0057F2D1, out of line
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
class CHeroMarriageInfo;
template CHeroMarriageInfo* __fastcall std::uninitialized_fill_n(CHeroMarriageInfo*, unsigned int, const CHeroMarriageInfo&);
