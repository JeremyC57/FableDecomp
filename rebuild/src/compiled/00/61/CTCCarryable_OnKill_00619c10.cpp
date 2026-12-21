// std::_Rb_tree<...>::clear() of the map<long, CRegion> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x006196D0 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00619C10, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_4, ruling R-B1-4): the tree type is the proven callee's: 0x006196D0 is STLport _M_erase of map<long, CRegion> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x006199D0 and 0x00619C10 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = map::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x006196D0 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CREGION
#include "stlport/fable_map.h"
#include "engine/CRegion.h"

template void std::_Rb_tree<long, std::pair<long const, CRegion>, std::_Select1st<std::pair<long const, CRegion> >, std::less<long>, std::allocator<std::pair<long const, CRegion> > >::clear();
