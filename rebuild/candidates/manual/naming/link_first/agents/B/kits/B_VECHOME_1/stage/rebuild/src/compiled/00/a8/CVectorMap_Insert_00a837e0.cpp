// CVectorMap<unsigned __int64, CANavQuadTreeNode*>::Insert(const unsigned __int64& key, CANavQuadTreeNode* const& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEXAB_KABQAVCANavQuadTreeNode@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A837E0, 114 bytes, thiscall, `ret 8`.
// Identity: Ego_r.pdb ?Insert@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEXAB_KABQAVCANavQuadTreeNode@@@Z;
//   nothing calls it (CNavQuadTree::LoadFromFile 0x00A7AF60 expands it).
// Callee: the vector's _M_insert_overflow 0x00A82480.
// Text: the shared CVectorMap header. The unit is /Gr: the grow member 0x00A82480 takes its helper's first two arguments in ecx and edx.
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template void CVectorMap<unsigned __int64, CANavQuadTreeNode*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >::Insert(const unsigned __int64& key, CANavQuadTreeNode* const& value);
