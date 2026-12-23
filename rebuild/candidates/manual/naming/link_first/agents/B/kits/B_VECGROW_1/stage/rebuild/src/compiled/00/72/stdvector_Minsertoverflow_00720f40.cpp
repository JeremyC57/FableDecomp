// std::vector<std::pair<CSkeletalMorphs::CEntry, float> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@V?$allocator@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@@2@@std@@IAEXPAU?$pair@VCEntry@CSkeletalMorphs@@M@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00720F40, 270 bytes, thiscall `ret 14h`.
// Identity (proven): called by AddMorph 0x0071CF70 and by push_back 0x007216F0 of the same vector; 12-byte elements.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0071F180 (the tail).
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CSkeletalMorphs.h; it had a vector of its own.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"
template void std::vector<std::pair<CSkeletalMorphs::CEntry, float>, std::allocator<std::pair<CSkeletalMorphs::CEntry, float> > >::_M_insert_overflow(std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> const &, std::__false_type const &, unsigned int, bool);
