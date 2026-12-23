// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x0043020A on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00674790, 51 bytes.
// Type: that of the landed callee 0x0043020A. The tree's own clear is 0x0043027A (size-optimised unit): operator= 0x00432B38 and erase 0x004753D4 of
//   this tree call it. This is the container's clear with the same work. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x004304E0's copy; its home 0x0043027A is the size form (EXTRA_RULES 2026-12-18)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::map<CCharString, long, std::less<CCharString >, std::allocator<std::pair<CCharString const, long > > >::clear();
