// std::map<CCharString, long>::operator[](const CCharString& k) -- STLport subscript: lower_bound, insert (k, 0) when absent, return the mapped long
// Leaf: ??A?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEAAJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00519230, 118 bytes, thiscall `ret 4`.
// Identity: map<CCharString, long> (FableWin.pdb has the member name): CWorldMap::LoadedScriptedMapBrushes and CDefStringTable::StringMap, both in Ego_r.pdb, reach it.
// Callees: _M_lower_bound 0x0047547D, CBasicString<char>::operator< 0x00429950, the CCharString copy constructor 0x0099EC30 and destructor 0x0099EAE0 (the temporary's key),
//   _Rb_tree::insert_unique(iterator, const value_type&) 0x00516AF0.
// Form: explicit instantiation of the shared stlport/fable_map.h template, with the opt-ins of the landed 0x009AC700.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template long& std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >::operator[](const CCharString&);
