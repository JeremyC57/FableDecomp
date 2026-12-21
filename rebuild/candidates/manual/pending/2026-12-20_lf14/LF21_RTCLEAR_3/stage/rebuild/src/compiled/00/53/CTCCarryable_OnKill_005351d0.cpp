// std::_Rb_tree<...>::clear() of the set<NUISystem::CComponent *> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00534C60 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCComponent@NUISystem@@PAV12@U?$_Identity@PAVCComponent@NUISystem@@@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@PAVCComponent@NUISystem@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005351D0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_3; CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00534C60 is STLport _M_erase of
//   set<NUISystem::CComponent *> (landed, see that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to 0x00534C60 finds one body of the 51-byte
//   clear shape (all bytes but the call displacement), this row, and the tree's _Rb_tree::clear spelling is bound nowhere else, so it is the
//   tree's own clear (a lone clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names:
//   best-evidence name (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00534C60 instead of emitting a
//   pick-any copy.
// Declarations: classes the row names only by pointer or as a template argument are forward-declared.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }

template void std::_Rb_tree<NUISystem::CComponent *, NUISystem::CComponent *, std::_Identity<NUISystem::CComponent *>, std::less<NUISystem::CComponent *>, std::allocator<NUISystem::CComponent *> >::clear();
