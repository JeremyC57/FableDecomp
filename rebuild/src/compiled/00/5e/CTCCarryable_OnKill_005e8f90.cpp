// std::_Rb_tree<...>::clear() of the map<long, unsigned long> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x005E8C00 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJK@std@@U?$_Select1st@U?$pair@$$CBJK@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJK@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E8F90, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_4, ruling R-B1-4): the tree type is the proven callee's: 0x005E8C00 is STLport _M_erase of map<long, unsigned long> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x005E8E10 and 0x005E8F90 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = map::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x005E8C00 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<long, std::pair<long const, unsigned long>, std::_Select1st<std::pair<long const, unsigned long> >, std::less<long>, std::allocator<std::pair<long const, unsigned long> > >::clear();
