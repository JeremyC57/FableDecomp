// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x005286D0 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@U?$_Select1st@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529FB0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, std::pair<CCharString, CWideString> >, std::_Select1st<std::pair<unsigned
//   __int64 const, std::pair<CCharString, CWideString> > >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const,
//   std::pair<CCharString, CWideString> > > >, the type of the landed callee 0x005286D0 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x0052AF40, directly follows the container's constructor 0x0052AF00 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase005286d0@@QAE@XZ, shared with 0x0052AF40.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, std::pair<CCharString, CWideString > >, std::_Select1st<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString > > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString > > > >::~_Rb_tree();
