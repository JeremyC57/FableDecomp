// std::_Rb_tree<unsigned long, pair<const unsigned long, long>, _Select1st<..>, less<unsigned long>, allocator<..> >::clear() -- STLport 4.6
//   _tree.h: when the tree holds nodes, erase from the root (_M_erase 0x004507A1 out of line), then reset the header links and the count
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEXXZ
// Respell (agent DEF47, 2026-12-07, DEF46 NAME_FIXES): was the made-up shared self ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (T3 flatten2
//   cluster). Template structure: the spelling the landed 0x005D8561 and ~_Rb_tree 0x004518E1 already bind here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451046, 41 bytes; size-optimised TU.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std {
template void _Rb_tree<unsigned long, pair<unsigned long const, long>, _Select1st<pair<unsigned long const, long> >, less<unsigned long>, allocator<pair<unsigned long const, long> > >::clear();
} // namespace std
