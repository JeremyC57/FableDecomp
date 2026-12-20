// std::_Rb_tree<...>::clear() of the set<CDisplayModeDesc> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x009C1DC0 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCDisplayModeDesc@@V1@U?$_Identity@VCDisplayModeDesc@@@std@@U?$less@VCDisplayModeDesc@@@3@V?$allocator@VCDisplayModeDesc@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C2270, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREECLEAR_1): the tree type is the proven callee's: 0x009C1DC0 is STLport _M_erase of set<CDisplayModeDesc> (the display-mode set of CDisplayManager::EnumerateDisplayModes 0x009C02D0, Ego_r.pdb; see that
//   row). This is the only out-of-line clear body over that callee in Fable.exe, so it is the tree's own clear (the landed precedent
//   0x004CFF70 / 0x004E7720 rule: one copy is _Rb_tree::clear; a second copy over the same tree is the container's inline clear, 0x006DC970).
//   Descriptive-by-library (STLport 4.6 spelling; the PDB name sets hold no STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_009c1dc0@CTCCarryable),
//   a group-1 collision with 37 other bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CDisplayModeDesc.h"

template void std::_Rb_tree<CDisplayModeDesc, CDisplayModeDesc, std::_Identity<CDisplayModeDesc>, std::less<CDisplayModeDesc>, std::allocator<CDisplayModeDesc> >::clear();
