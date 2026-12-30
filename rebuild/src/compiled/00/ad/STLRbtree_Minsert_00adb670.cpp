// std::_Rb_tree::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- link a new node for the optimiser's group-info map (map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>) below y, fix the header's leftmost/rightmost/root, rebalance
// Leaf: ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Select1st@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADB670, 0xCB bytes (+ int3 padding), thiscall, `ret 14h` (hidden iterator
// result, x, y, v, w), returns the result pointer.
// Identity: 0x1C-byte node (0x10 link block + 12-byte value) keyed by an unsigned long at +0x10 (`cmp eax,[ebx+10h]
// ; jb` = less<unsigned long>): Ego_r.pdb map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> (CGroupInfo
// {ulong Count; long BlockIndex}), the tree whose landed insert_unique is 0x00ADBA40. Catalog
// "std_set_insert_uint_triple" is descriptive.
// Callees: malloc @ 0x00BFEA0E (_M_create_node, allocate(1)), _Rb_global<bool>::_Rebalance(x, root) @ 0x0042971D
// (__cdecl).
// Shape: STLport 4.x `if (y == header || (w == 0 && (x != 0 || comp(key(v), key(y))))) { z = create(v); left(y) = z;
// if (y == header) { root = z; rightmost = z; } else if (y == leftmost) leftmost = z; } else { z = create(v);
// right(y) = z; if (y == rightmost) rightmost = z; } parent(z) = y; left(z) = right(z) = 0; _Rebalance(z, root);
// ++count; return iterator(z);` -- each branch has its own inlined _M_create_node (placement-new null test, the
// value copied as three dwords).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CVertexGroupBlockOptimiser.h"
typedef std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> CGroupInfoEntry;
typedef std::_Rb_tree<unsigned long, CGroupInfoEntry, std::_Select1st<CGroupInfoEntry>, std::less<unsigned long>, std::allocator<CGroupInfoEntry> > CGroupInfoTree;
template CGroupInfoTree::iterator CGroupInfoTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const CGroupInfoEntry&, std::_Rb_tree_node_base*);
