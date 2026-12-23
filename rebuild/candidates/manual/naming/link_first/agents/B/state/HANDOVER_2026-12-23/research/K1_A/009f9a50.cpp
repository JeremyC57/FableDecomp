// std::map<long, CCharString>::clear() -- STLport 4.6: the tree's clear, expanded: erase every node and reset the header
// Leaf: ?clear@?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F9A50, 51 bytes. Callee: _Rb_tree<long, pair<const long, CCharString> >::_M_erase @ 0x00451B4B.
// Identity: the tree's own clear() is the size copy 0x00453607, so this second body is the map member; it stands among the CProfileManager functions, whose
//   IDToProfileName is a map<long, CCharString> (Ego_r.pdb). Nothing calls it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
template void std::map<long, CCharString, std::less<long>, std::allocator<std::pair<const long, CCharString > > >::clear();
