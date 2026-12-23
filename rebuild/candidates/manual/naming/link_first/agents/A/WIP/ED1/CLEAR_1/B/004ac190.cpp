// std::_Rb_tree<...>::clear() of the set<CCharString> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x004ABA70 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AC190, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_4): the tree type is the proven callee's: 0x004ABA70 is STLport _M_erase of set<CCharString> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x004AC190 and 0x00708DD0 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x004AC190 is the tree's own clear and the higher one 0x00708DD0 the container's
//   (two units, global_console.obj and tc_hero_attachable_appearance_modifiers.obj; the later unit brings the container's clear). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x004ABA70 instead of emitting
//   a pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString> >::clear();
