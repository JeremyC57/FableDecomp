// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00527950 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_K_K@std@@U?$_Select1st@U?$pair@$$CB_K_K@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_K_K@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00528E90, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, unsigned __int64>, std::_Select1st<std::pair<unsigned __int64 const,
//   unsigned __int64> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, unsigned __int64> > >, the type of the landed
//   callee 0x00527950 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00529EE0, directly follows the container's constructor 0x00529EA0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00527950@@QAE@XZ, shared with 0x00529EE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, unsigned __int64 >, std::_Select1st<std::pair<unsigned __int64 const, unsigned __int64 > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, unsigned __int64 > > >::~_Rb_tree();
