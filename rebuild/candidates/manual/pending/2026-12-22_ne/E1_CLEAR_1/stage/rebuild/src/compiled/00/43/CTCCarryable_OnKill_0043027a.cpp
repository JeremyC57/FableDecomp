// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x0043020A on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043027A, 41 bytes, size-optimised unit.
// Type: that of the landed callee 0x0043020A (map<CCharString, long>). The tree's own clear, as its operator= 0x00432B38 and erase 0x004753D4 call
//   it; the container's clear is 0x00674790. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ?OnKill@T@@QAEXXZ, whose callee had an invented name too.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, long >, std::_Select1st<std::pair<CCharString const, long > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, long > > >::clear();
