// std::_Rb_tree<...>::clear() of the map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00553690 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00553BA0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_2, ruling R-B1-4): the tree type is the proven callee's: 0x00553690 is STLport _M_erase of map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent> > (landed, see
//   that row). Exe call xrefs of that _M_erase hold exactly two 51-byte clear bodies, 0x005537B0 and 0x00553BA0, byte-identical but the rel32
//   call displacement (no identical-code folding): the container's clear (STLport's inline forwarder to _M_t.clear(), emitted out of line
//   with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding: both unreferenced; $MAP OPEN; no PDB set holds STLport clears); pair order is the
//   best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear): lower = map::clear, higher =
//   _Rb_tree::clear; correct if a binding appears. Best-guess name (descriptive_names.tsv line, basis one-source:callee-tree + R-B1-4 pair order).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only (the TU calls the owner row 0x00553690 instead of
//   emitting a pick-any copy that drags in a differing CCountedPointer<NUISystem::CComponent> destructor copy).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CUIDef.h"
namespace NUISystem { class CComponent; }

template void std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent> >, std::_Select1st<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent> > >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent> > > >::clear();
