// std::map<CCharString, unsigned long>::operator[](const CCharString& key) -- STLport 4.6 _map.h
// Leaf: ??A?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEAAKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042D131; size-optimised TU, no frame pointer.
// Name: CManager::GetReplacementTextureName 0x009CE050 binds this address with it (Ego_r.pdb instance).
// Callees: _M_lower_bound 0x0042AD34, std::less<CCharString>::operator() 0x0042AAB3, map::insert(iterator, const value_type&) 0x0042CDA6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template unsigned long& std::map<CCharString, unsigned long>::operator[](const CCharString&);
