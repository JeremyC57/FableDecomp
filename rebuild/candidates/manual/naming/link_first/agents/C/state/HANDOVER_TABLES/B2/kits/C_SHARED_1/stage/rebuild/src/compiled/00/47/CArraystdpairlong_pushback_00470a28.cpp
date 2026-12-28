// std::vector<pair<unsigned long, CDefString>>::resize(size_type n, const pair<unsigned long, CDefString>& x) -- erase the tail, or insert the missing elements
// Leaf: ?resize@?$vector@U?$pair@KVCDefString@@@std@@V?$allocator@U?$pair@KVCDefString@@@std@@@2@@std@@QAEXIABU?$pair@KVCDefString@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00470A28, thiscall, `ret 8`.
// Identity: called by CSoundMap::TransferBinaryIn 0x0047042A.
// Callees: erase(first, last) 0x00470A66, _M_fill_insert 0x00470A9C.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
typedef std::pair<unsigned long, CDefString> CDefPair;

template void std::vector<CDefPair>::resize(size_type, const CDefPair&);
