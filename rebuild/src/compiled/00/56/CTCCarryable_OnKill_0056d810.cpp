// std::_Rb_tree<...>::clear() of the map<NUISystem::CMenuEntry *, CQuestManager::CBoast> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x0056D440 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056D810, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_4): the tree type is the proven callee's: 0x0056D440 is STLport _M_erase of map<NUISystem::CMenuEntry *, CQuestManager::CBoast> (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x0056D810 and 0x0056DC80 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x0056D810 is the tree's own clear and the higher one 0x0056DC80 the container's
//   (both in tc_boast_ui.obj; one unit). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x0056D440 instead of emitting
//   a pick-any copy.
// Declarations: classes the row names only by pointer or as a template argument are forward-declared.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"
namespace NUISystem { class CMenuEntry; }

template void std::_Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > >::clear();
