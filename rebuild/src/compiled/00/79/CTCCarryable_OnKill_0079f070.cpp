// std::_Rb_tree<...>::clear() of the set<CThing*> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x0079EEC0 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F070, 51 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (CX1 CX1_RTREECLEAR_1, B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x0079EEC0 is STLport _M_erase of set<CThing*>
//   (landed LF16_RTREECALLEE_1). This is the only out-of-line clear body over that callee in Fable.exe (exe call xrefs of 0x0079EEC0:
//   the tree's ~_Rb_tree / container destructors, 0x0079E990 (~CTCPhysicalShieldSpell), and this row), so it is the tree's own clear (landed precedent 0x004CFF70 /
//   0x004E7720; batch-3 ruling: a lone clear body over a proven callee needs no pair order). Descriptive (one-source:callee-tree; STLport
//   4.6 spelling, no PDB name set holds STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_0079eec0@CTCCarryable),
//   a group-1 collision with the other bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;

template void std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> >::clear();
