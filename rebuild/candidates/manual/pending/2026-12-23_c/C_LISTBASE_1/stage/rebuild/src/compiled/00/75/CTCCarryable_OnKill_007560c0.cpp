// std::_Rb_tree<...>::clear() of the map<CCharString, std::pair<long, long> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00755E80 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007560C0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_5): the tree type is the proven callee's: 0x00755E80 is STLport _M_erase of map<CCharString, std::pair<long, long> > (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x007560C0 and 0x007563E0 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x007560C0 is the tree's own clear and the higher one 0x007563E0 the container's
//   (both in tc_hero_remember_crimes.obj; one unit). Trials and table: link_first/agents/B/plans/O2_CLEARA/CLEAR_ORDER.md. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00755E80 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "stlport/fable_map.h"
#include "fable_string.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, long> >, std::_Select1st<std::pair<CCharString const, std::pair<long, long> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, long> > > >::clear();
