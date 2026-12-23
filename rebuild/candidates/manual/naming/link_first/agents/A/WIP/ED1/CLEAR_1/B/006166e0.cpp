// std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent *>::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x00613AE0 on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@7@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006166E0, 51-byte shape, speed TU; one call, at 0x006096E0 (CTCInventoryMap).
// Identity (LF21, LF21_RTCLEAR_4): the tree type is the proven callee's: 0x00613AE0 is STLport _M_erase of map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent *> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x00615250 and 0x006166E0 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x00615250 is the tree's own clear and the higher one 0x006166E0 the container's
//   (both in tc_inventory_map.obj; one unit). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x00613AE0 instead of emitting
//   a pick-any copy.
// Declarations: classes the row names only by pointer or as a template argument are forward-declared.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_map.h"
#include "engine/CHeroLogBook.h"
namespace NUISystem { class CComponent; }

template void std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent * >::clear();
