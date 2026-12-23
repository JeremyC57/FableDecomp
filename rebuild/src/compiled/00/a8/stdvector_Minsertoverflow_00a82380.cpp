// std::vector<std::pair<unsigned __int64, bool> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport growth: a new block, the head, n copies of x, the tail unless atEnd; the old block goes
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@_K_N@std@@V?$allocator@U?$pair@_K_N@std@@@2@@std@@IAEXPAU?$pair@_K_N@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A82380, 252 bytes, thiscall, `ret 14h`.
// Identity: STLport 4.6 stl/_vector.c. The vector of CNavSwitchableLeafNode::UniqueIDsOpen, CVectorMap<unsigned __int64, bool> (Ego_r.pdb);
//   called by the two constructors 0x00A79930 and 0x00A79A30 and by the map's Insert 0x00A83770.
// Text: the shared STLport header. The unit is /Gr: the tail __uninitialized_copy takes first and last in ecx and edx.
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

typedef std::pair<unsigned __int64, bool> CValue;
template void std::vector<CValue>::_M_insert_overflow(CValue*, const CValue&, const std::__false_type&, unsigned int, bool);
