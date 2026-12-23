// std::map<CCharString, long>::operator[](const CCharString& k) -- STLport 4.6 subscript: lower_bound, insert (k, 0) when absent, return the mapped long
// Leaf: ??A?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEAAJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00519230, 118 bytes, `ret 4`. Fifteen callers in several units.
// Callees: _M_lower_bound @ 0x0047547D, CBasicString<char>::operator< @ 0x00429950, CCharString copy constructor @ 0x0099EC30 / destructor @ 0x0099EAE0,
//   _Rb_tree::insert_unique(iterator, const value_type&) @ 0x00516AF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template long& std::map<CCharString, long>::operator[](const CCharString&);
