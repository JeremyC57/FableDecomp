// std::vector<std::pair<unsigned __int64, CANavQuadTreeNode*> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport growth: a new block, the head, n copies of x, the tail unless atEnd; the old block goes
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@_KPAVCANavQuadTreeNode@@@std@@@2@@std@@IAEXPAU?$pair@_KPAVCANavQuadTreeNode@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A82480, 252 bytes, thiscall, `ret 14h`.
// Identity: STLport 4.6 stl/_vector.c. The vector of CNavQuadTree::SwitchableNodes, CVectorMap<unsigned __int64, CANavQuadTreeNode*>
//   (Ego_r.pdb); called by CNavQuadTree::LoadFromFile 0x00A7AF60 and by the map's Insert 0x00A837E0.
// Text: the shared STLport header. The unit is /Gr: the tail __uninitialized_copy takes first and last in ecx and edx.
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
class CANavQuadTreeNode;

typedef std::pair<unsigned __int64, CANavQuadTreeNode*> CValue;
template void std::vector<CValue>::_M_insert_overflow(CValue*, const CValue&, const std::__false_type&, unsigned int, bool);
