// std::__copy_ptrs(CHeroMarriageInfo* first, last, result, __false_type) -- passes the range to std::__copy 0x0057F29E
// Leaf: ??$__copy_ptrs@PAVCHeroMarriageInfo@@PAV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@00ABU__false_type@0@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F929, 21 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types. The callee is only declared.
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)
namespace std {
template <> CHeroMarriageInfo* FABLE_FASTCALL __copy<CHeroMarriageInfo*, CHeroMarriageInfo*, int>(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const random_access_iterator_tag&, int*);
template CHeroMarriageInfo* FABLE_FASTCALL __copy_ptrs<CHeroMarriageInfo*, CHeroMarriageInfo*>(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const __false_type&);
}
