// std::_Rb_tree<...>::clear() of the set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00882BC0 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@PAU123@U?$_Identity@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883C20, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_5, ruling R-B1-4): the tree type is the proven callee's: 0x00882BC0 is STLport _M_erase of set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x008832C0 and 0x00883C20 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = set::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00882BC0 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#include "stlport/fable_map.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

template void std::_Rb_tree<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *, NScreenEffect::CScreenEffectPriorityStack::CStackEntry *, std::_Identity<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *>, std::less<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *>, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CStackEntry *> >::clear();
