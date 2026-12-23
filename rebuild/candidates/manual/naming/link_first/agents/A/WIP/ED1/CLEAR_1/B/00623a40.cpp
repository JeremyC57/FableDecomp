// std::_Rb_tree<...>::clear() of the map<CThing *, NUISystem::CComponent *> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00623560 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00623A40, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_5): the tree type is the proven callee's: 0x00623560 is STLport _M_erase of map<CThing *, NUISystem::CComponent *> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x00623A40 and 0x006240C0 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x00623A40 is the tree's own clear and the higher one 0x006240C0 the container's
//   (both in tc_inventory_quests.obj; one unit). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00623560 instead of emitting
//   a pick-any copy.
// Declarations: classes the row names only by pointer or as a template argument are forward-declared.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;
namespace NUISystem { class CComponent; }

template void std::_Rb_tree<CThing *, std::pair<CThing *const, NUISystem::CComponent *>, std::_Select1st<std::pair<CThing *const, NUISystem::CComponent *> >, std::less<CThing *>, std::allocator<std::pair<CThing *const, NUISystem::CComponent *> > >::clear();
