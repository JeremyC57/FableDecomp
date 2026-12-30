// CTCIdleScheduler::Clear() -- forget the preferred idle group and the last-checked frame and empty both idle maps (state groups and their weights)
// Leaf: ?Clear@CTCIdleScheduler@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008018B0, 97 bytes (+ int3 padding), __fastcall, plain `ret`.
//   Callers: the CTCIdleScheduler(CThing&) ctor 0x004E1537 (vtable 0x012426C4, after building both maps) and
//   CThingAICreature::SetNewBrain 0x00833010 (on the interface-0xD3 component).
// Name: Ego_r.pdb `?Clear@CTCIdleScheduler@@QAEXXZ` (donor 0x00805C30, first after the class's inline members; the
//   landed ChooseNewIdle 0x00801A50 / IsPreferredIdle 0x00801BE0 follow it in retail); the catalog's
//   "LTextBinTree_RebuildWalkerArray" is descriptive.
// Callees: STLport `_Rb_tree::_M_erase(node)` of the two maps -- 0x004DA468 (map<EIdleStateGroup, CAIStateGroupBase*>)
//   and 0x004DA43B (map<EIdleStateGroup, long>), both in the /Os CTCIdleScheduler ctor TU (manifest "BuildTreeArray" is
//   propagated).
// Layout = Ego_r.pdb CTCIdleScheduler with retail 12-byte STLport maps: IdleStates +0x0c, IdleStatesWeight +0x18,
//   Preferred +0x24, FrameLastChecked +0x28 (PDB +0x2c/+0x30). Local model: no engine header for this class.
// Shape: both scalar zeroes first (one shared zero register), then STLport `clear()` inlined per map:
//   `if (_M_node_count != 0) { _M_erase(_M_root()); _M_leftmost() = header; _M_root() = 0; _M_rightmost() = header;
//   _M_node_count = 0; }`, the header pointer re-read for every store.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY   // 0x004DA43B, 0x004DA468
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CTCIdleScheduler.h"
// STLport's one-line body, given here so that the two functions get this file's options and not the ones set at its end
template <> inline void std::map<EIdleStateGroup, CAIStateGroupBase*>::clear() { _M_t.clear(); }
template <> inline void std::map<EIdleStateGroup, long>::clear() { _M_t.clear(); }
void CTCIdleScheduler::Clear()
{
    FrameLastChecked = 0;
    Preferred = (EIdleStateGroup)0;
    IdleStates.clear();
    IdleStatesWeight.clear();
}
#ifdef _MSC_VER
#pragma optimize("s", on)                          // the unused copies of the two clear functions are the ones of 0x004DBBED and 0x004DBC3A
#endif
