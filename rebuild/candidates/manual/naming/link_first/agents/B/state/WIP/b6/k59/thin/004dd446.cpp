// std::_Rb_tree<CDefString, pair<CDefString const, long>, ..>::_Rb_tree(const CCompareDefString<long>&, const allocator&) -- STLport 4.6: the base, the count, the empty header
// Leaf: ??0?$_Rb_tree@VCDefString@@U?$pair@$$CBVCDefString@@J@std@@U?$_Select1st@U?$pair@$$CBVCDefString@@J@std@@@3@V?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@3@@std@@QAE@ABV?$CCompareDefString@J@@ABV?$allocator@U?$pair@$$CBVCDefString@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD446, 42 bytes, compiled for size.
// Identity: called by the map constructor 0x004DF974 only; it calls the base 0x004DBB49, then clears the count and links the empty header. Was
//   TextureFormat_Handler_13 on a row-local class (propagated label).
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
template std::_Rb_tree<CDefString, std::pair<CDefString const, long>, std::_Select1st<std::pair<CDefString const, long> >, CCompareDefString<long>, std::allocator<std::pair<CDefString const, long> > >::_Rb_tree(const CCompareDefString<long>&, const std::allocator<std::pair<CDefString const, long> >&);
