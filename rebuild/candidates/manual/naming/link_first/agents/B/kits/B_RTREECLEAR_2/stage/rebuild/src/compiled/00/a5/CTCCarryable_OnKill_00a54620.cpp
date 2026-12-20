// std::_Rb_tree<...>::clear() of the map / multimap<CCharString, float> (one _Rb_tree type) tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00A54240 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54620, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREECLEAR_1): the tree type is the proven callee's: 0x00A54240 is STLport _M_erase of map / multimap<CCharString, float> (one _Rb_tree type) (C3DAnimationStats::TimingEvents, Ego_r.pdb; see that
//   row). This is the only out-of-line clear body over that callee in Fable.exe, so it is the tree's own clear (the landed precedent
//   0x004CFF70 / 0x004E7720 rule: one copy is _Rb_tree::clear; a second copy over the same tree is the container's inline clear, 0x006DC970).
//   Descriptive-by-library (STLport 4.6 spelling; the PDB name sets hold no STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_00a54240@CTCCarryable),
//   a group-1 collision with 37 other bodies of this shape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, float>, std::_Select1st<std::pair<CCharString const, float> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, float> > >::clear();
