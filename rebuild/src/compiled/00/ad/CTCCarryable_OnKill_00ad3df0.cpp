// std::_Rb_tree<...>::clear() of the map<pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00AD3300 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD3DF0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREECLEAR_1): the tree type is the proven callee's: 0x00AD3300 is STLport _M_erase of map<pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (the local tree of COptimisedPrimitive::Initialise 0x00ACA830, Ego_r.pdb; see that
//   row). This is the only out-of-line clear body over that callee in Fable.exe, so it is the tree's own clear (the landed precedent
//   0x004CFF70 / 0x004E7720 rule: one copy is _Rb_tree::clear; a second copy over the same tree is the container's inline clear, 0x006DC970).
//   Descriptive-by-library (STLport 4.6 spelling; the PDB name sets hold no STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_00ad3300@CTCCarryable),
//   a group-1 collision with 37 other bodies of this shape.
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template void std::_Rb_tree<std::pair<long, long>, std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Select1st<std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > >, std::less<std::pair<long, long> >, std::allocator<std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > >::clear();
