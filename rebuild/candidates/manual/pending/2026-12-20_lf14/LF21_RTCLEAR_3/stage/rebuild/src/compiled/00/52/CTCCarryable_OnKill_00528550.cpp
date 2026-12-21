// std::_Rb_tree<...>::clear() of the map<unsigned __int64, unsigned __int64> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00527950 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_K_K@std@@U?$_Select1st@U?$pair@$$CB_K_K@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_K_K@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00528550, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_3; CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00527950 is STLport _M_erase of
//   map<unsigned __int64, unsigned __int64> (landed, see that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to 0x00527950 finds one body of the 51-byte
//   clear shape (all bytes but the call displacement), this row, and the tree's _Rb_tree::clear spelling is bound nowhere else, so it is the
//   tree's own clear (a lone clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names:
//   best-evidence name (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00527950 instead of emitting a
//   pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, unsigned __int64>, std::_Select1st<std::pair<unsigned __int64 const, unsigned __int64> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, unsigned __int64> > >::clear();
