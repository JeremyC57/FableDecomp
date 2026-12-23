// CVectorMap<unsigned __int64, bool>::Insert(const unsigned __int64& key, const bool& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@_K_NV?$CKeyPairCompareLess@_K_N@@@@QAEXAB_KAB_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A83770, 109 bytes, thiscall, `ret 8`.
// Identity: Ego_r.pdb ?Insert@?$CVectorMap@_K_NV?$CKeyPairCompareLess@_K_N@@@@QAEXAB_KAB_N@Z; nothing calls it (the two
//   CNavSwitchableLeafNode constructors expand it).
// Callee: the vector's _M_insert_overflow 0x00A82380.
// Text: the shared CVectorMap header. The unit is /Gr: the grow member 0x00A82380 takes its helper's first two arguments in ecx and edx.
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned __int64, bool, CKeyPairCompareLess<unsigned __int64, bool> >::Insert(const unsigned __int64& key, const bool& value);
