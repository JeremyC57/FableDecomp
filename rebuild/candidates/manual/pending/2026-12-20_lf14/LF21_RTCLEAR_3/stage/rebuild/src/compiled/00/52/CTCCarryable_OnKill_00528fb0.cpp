// std::_Rb_tree<...>::clear() of the map<unsigned __int64, std::pair<CCharString, CWideString> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x005286D0 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@U?$_Select1st@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00528FB0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_3; CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x005286D0 is STLport _M_erase of
//   map<unsigned __int64, std::pair<CCharString, CWideString> > (landed, see that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to 0x005286D0 finds one body of the 51-byte
//   clear shape (all bytes but the call displacement), this row, and the tree's _Rb_tree::clear spelling is bound nowhere else, so it is the
//   tree's own clear (a lone clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names:
//   best-evidence name (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x005286D0 instead of emitting a
//   pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, std::pair<CCharString, CWideString> >, std::_Select1st<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString> > >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString> > > >::clear();
