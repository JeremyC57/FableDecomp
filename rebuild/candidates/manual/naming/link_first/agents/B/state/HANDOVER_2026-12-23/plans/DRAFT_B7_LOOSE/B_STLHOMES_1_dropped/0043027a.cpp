// std::_Rb_tree<CCharString, pair<const CCharString, long>, ...>::clear() -- STLport 4.6: erase every node, then reset the header to the empty state
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043027A, 41 bytes, thiscall, size TU.
// Identity: the landed 0x0043151D, 0x00432B38 (this tree's operator=) and 0x004753D4 (its erase(first, last)) bind this name here. It calls 0x0043020A, the _M_erase of
//   the same tree. map<CCharString, long> and multimap<CCharString, long> hold the same tree type, so the multimap callers (0x00463334, 0x00463732) call it too.
// Was the stand-in T::OnKill (propagated label CTCCarryable::OnKill).
// Form: explicit instantiation of the shared stlport/fable_map.h template, as the landed 0x005795C3 (map<CCharString, unsigned long>).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
// the size pragma follows the includes, as in the landed 0x00453607
#pragma optimize("s", on)
template void std::_Rb_tree<CCharString, std::pair<const CCharString, long>, std::_Select1st<std::pair<const CCharString, long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >::clear();
