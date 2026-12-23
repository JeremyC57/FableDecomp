// std::vector<CSkeletalMorphs::CEntry>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCEntry@CSkeletalMorphs@@V?$allocator@VCEntry@CSkeletalMorphs@@@std@@@std@@IAEXPAVCEntry@CSkeletalMorphs@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081C160, 259 bytes, thiscall `ret 14h`.
// Identity (proven): its one caller is _M_fill_insert 0x0081CF90 of vector<CSkeletalMorphs::CEntry>, which resize 0x0081DF50 (FableWin.pdb) calls.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CSkeletalMorphs.h; it had a vector of its own.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"
template void std::vector<CSkeletalMorphs::CEntry, std::allocator<CSkeletalMorphs::CEntry> >::_M_insert_overflow(CSkeletalMorphs::CEntry *, CSkeletalMorphs::CEntry const &, std::__false_type const &, unsigned int, bool);
