// std::_Rb_tree<...>::clear() of the map<void *, CBulletTimeManager::CBulletTimeInfo> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x004AA650 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C6790, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_4, ruling R-B1-4): the tree type is the proven callee's: 0x004AA650 is STLport _M_erase of map<void *, CBulletTimeManager::CBulletTimeInfo> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x004ABB90 and 0x004C6790 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = map::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x004AA650 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"

template void std::_Rb_tree<void *, std::pair<void *const, CBulletTimeManager::CBulletTimeInfo>, std::_Select1st<std::pair<void *const, CBulletTimeManager::CBulletTimeInfo> >, std::less<void *>, std::allocator<std::pair<void *const, CBulletTimeManager::CBulletTimeInfo> > >::clear();
