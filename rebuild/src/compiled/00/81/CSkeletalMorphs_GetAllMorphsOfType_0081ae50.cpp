// CSkeletalMorphs::GetAllMorphsOfType(unsigned long type, vector<CSkeletalMorphs::CEntry>* out) -- copy every morph entry whose key equals type (the equal range of the sorted map) into out; false when there is none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081AE50, length 117 bytes (`ret 8`).
// Callees: the map's LowerBound @ 0x00819F70 and UpperBound @ 0x00819FD0 (key by reference; catalog labels name other
// CVectorMap instantiations -- byte-twin propagation), out->resize(n) @ 0x0081DF50 (catalog: vector<pair<CCharString,long>>::resize, propagated).
// Layout: as 0x0081ADC0 -- Morphs (12-byte vector of {key, CEntry}) at +0; CEntry is 8 bytes {long, ushort, bool}.
// Shape: the copy loop is signed (`jle`/`jl`), out's begin re-read each pass (`*(begin()+i)`), the source walked as a
// post-incremented pointer `(first++)->second` (puts `add ecx,0Ch` between the two dword copies); the false exit is the
// fall-out `return false` after the `if (first != last) {...}` block.
// Leaf: ?GetAllMorphsOfType@CSkeletalMorphs@@QBE_NKAAV?$vector@VCEntry@CSkeletalMorphs@@V?$allocator@VCEntry@CSkeletalMorphs@@@std@@@std@@@Z
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CSkeletalMorphs.h"

bool CSkeletalMorphs::GetAllMorphsOfType(unsigned long type, std::vector<CEntry>& entries) const
{
    const std::pair<unsigned long, CEntry>* first = Morphs.LowerBound(type);
    const std::pair<unsigned long, CEntry>* last = Morphs.UpperBound(type);
    if (first != last) {
        long count = last - first;
        entries.resize(count);
        for (long i = 0; i < count; ++i)
            entries[i] = (first++)->second;
        return true;
    }
    return false;
}
