// std::_Rb_tree<...>::clear() of the map<CCharString, pair<long, CDateAndTime> > tree -- STLport 4.6 _tree.h clear(): when the tree holds
//   nodes, _M_erase 0x0071F8F0 on the root (header->parent), then the header's left / parent / right reset (re-read per store) and the
//   count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720130, 51 bytes, speed TU.
// Identity (CX1 CX1_RTREECLEAR_1, B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x0071F8F0 is STLport _M_erase of
//   map<CCharString, pair<long, CDateAndTime> > (landed LF17_RTREECALLEE_3). This is the only out-of-line clear body over that callee in
//   Fable.exe (exe call xrefs of 0x0071F8F0: itself, ~_Rb_tree 0x007208E0, ~map 0x00720E80, ~CTCHeroMorph 0x007223D0 and this row), so it is the tree's own clear (landed precedent 0x004CFF70 / 0x004E7720; batch-3 ruling: a lone clear body over a proven
//   callee needs no pair order). Descriptive (one-source:callee-tree; STLport 4.6 spelling, no PDB name set holds STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling
//   ?Detach_0071f8f0@CTCCarryable), a group-1 collision with the other bodies of this shape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, CDateAndTime> >, std::_Select1st<std::pair<CCharString const, std::pair<long, CDateAndTime> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, CDateAndTime> > > >::clear();
