// std::_Rb_tree<...>::clear() of the map<EOpinionReactionType, EOpinionTargetingConditionType > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x0067A800 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067B220, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_2, ruling R-B1-4): the tree type is the proven callee's: 0x0067A800 is STLport _M_erase of map<EOpinionReactionType, EOpinionTargetingConditionType > (landed, see
//   that row). Exe call xrefs of that _M_erase hold exactly two 51-byte clear bodies, 0x0067AF90 and 0x0067B220, byte-identical but the rel32
//   call displacement (no identical-code folding): the container's clear (STLport's inline forwarder to _M_t.clear(), emitted out of line
//   with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = map::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "stlport/fable_map.h"
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionTargetingConditionType.h"

template void std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, EOpinionTargetingConditionType >, std::_Select1st<std::pair<EOpinionReactionType const, EOpinionTargetingConditionType > >, std::less<EOpinionReactionType >, std::allocator<std::pair<EOpinionReactionType const, EOpinionTargetingConditionType > > >::clear();
