// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00824830 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00825830, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<unsigned __int64, unsigned __int64, std::_Identity<unsigned __int64>, std::less<unsigned __int64>, std::allocator<unsigned
//   __int64> >, the type of the landed callee 0x00824830 (_M_erase).
// Order: of the two bodies over this callee this is the lower, the other is 0x00825F20; VC7.1 writes a called function before its caller, and the
//   container's destructor calls ~_Rb_tree (EXTRA_RULES 2026-12-23). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00824830@@QAE@XZ, shared with 0x00825F20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned __int64, unsigned __int64, std::_Identity<unsigned __int64 >, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >::~_Rb_tree();
