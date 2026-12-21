// std::_Rb_tree<...>::clear() of the map<CThingCreatureBase *, CTCDivineWrath::PerCreatureInfo> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00792300 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00792730, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_3; CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00792300 is STLport _M_erase of
//   map<CThingCreatureBase *, CTCDivineWrath::PerCreatureInfo> (landed, see that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to 0x00792300 finds one body of the 51-byte
//   clear shape (all bytes but the call displacement), this row, and the tree's _Rb_tree::clear spelling is bound nowhere else, so it is the
//   tree's own clear (a lone clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names:
//   best-evidence name (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00792300 instead of emitting a
//   pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_map.h"
#include "engine/CTCDivineWrath.h"

template void std::_Rb_tree<CThingCreatureBase *, std::pair<CThingCreatureBase *const, CTCDivineWrath::PerCreatureInfo>, std::_Select1st<std::pair<CThingCreatureBase *const, CTCDivineWrath::PerCreatureInfo> >, std::less<CThingCreatureBase *>, std::allocator<std::pair<CThingCreatureBase *const, CTCDivineWrath::PerCreatureInfo> > >::clear();
