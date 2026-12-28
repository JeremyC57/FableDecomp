// std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::resize(size_type n, const value_type& x) -- shorter: erase the tail; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$allocator@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@@2@@std@@QAEXIABU?$pair@KVCEntry@CSkeletalMorphs@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D9F0, 87 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// The element is that of CSkeletalMorphs::Morphs (12 bytes); caller 0x0081DF20.
// Callees: __copy 0x00819440 (__fastcall; from the expanded erase) and _M_fill_insert 0x0081CE50, both out of line.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CSkeletalMorphs.h"

typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;
template void std::vector<CMorph>::resize(unsigned int, const CMorph&);
