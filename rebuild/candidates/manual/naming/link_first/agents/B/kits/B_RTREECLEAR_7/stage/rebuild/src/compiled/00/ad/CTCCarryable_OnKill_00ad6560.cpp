// std::_Rb_tree<...>::clear() of the map<unsigned long, QuadricOptimiserInternals::CContractionReference> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00AD5240 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6560, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREECLEAR_7, ruling R-B1-4): the tree type is the proven callee's: 0x00AD5240 is STLport _M_erase of map<unsigned long, QuadricOptimiserInternals::CContractionReference> (COptimisedVertex::PairContractions, Ego_r.pdb; see that
//   row). Retail holds two byte-identical clear bodies over that callee, 0x00AD5E90 and 0x00AD6560 (no identical-code folding): the container's
//   clear (STLport's inline forwarder to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding, $MAP OPEN, no PDB set holds STLport clears, no constructor adjacency); pair order is a best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear); bytes identical; correct if a binding appears:
//   lower = map::clear, higher = _Rb_tree::clear. Best-guess name (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference>, std::_Select1st<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference> > >::clear();

