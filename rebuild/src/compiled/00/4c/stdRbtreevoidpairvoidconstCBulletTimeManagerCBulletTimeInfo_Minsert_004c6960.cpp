// std::_Rb_tree<void*, pair<void* const, CBulletTimeManager::CBulletTimeInfo>, ...>::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- STLport: link a new bullet-time entry node left or right of y, fix the header links, rebalance, count it
// Leaf: ?_M_insert@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C6960, length 208 bytes (203 + int3 padding), `ret 14h` (hidden iterator result, x, y, v, w).
// Identity: CBulletTimeManager::BulletTimeInfoMap (map<void*, CBulletTimeInfo>, 0x1c-byte nodes): called by insert_unique(v)
// 0x004C6A30 and insert_unique(hint, v) 0x004C6BC0, under the landed map operator[] 0x004C6E00 that
// CBulletTimeManager::SetBulletTimeSlowdownMultiplier 0x004C6170 calls. The catalog "ListNode_InsertSplineData" is a
// propagated label.
// Callees: malloc @ 0x00BFEA0E, _Rb_global<bool>::_Rebalance(node, root&) @ 0x0042971D (__cdecl).
// Shape: STLport 4.x _M_insert with `_M_create_node` inlined at both sites (the 12-byte value is a trivial three-dword
// copy, small enough for the inline budget; compare 0x004C4890 / 0x004C4F70, where the right-hand site stays out of line);
// keys compare unsigned (`jb`).
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@U?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@2@0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CBulletTimeManager {
public:
    class CBulletTimeInfo {                                  // Ego_r.pdb, 8 bytes
    public:
        float Multiplier;                                    // +0x0
        float SoundPitch;                                    // +0x4
    };
};
typedef std::_Rb_tree<void*, std::pair<void* const, CBulletTimeManager::CBulletTimeInfo>, std::_Select1st<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> >, std::less<void* >, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<void* const, CBulletTimeManager::CBulletTimeInfo>&, std::_Rb_tree_node_base*);
