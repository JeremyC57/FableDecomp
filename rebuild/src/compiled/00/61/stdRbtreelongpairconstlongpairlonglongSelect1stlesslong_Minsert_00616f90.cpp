// std::_Rb_tree<long, pair<const long, pair<long, long> >, _Select1st, less<long> >::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- STLport red-black tree node insert for map<long, pair<long,long> >: link a new node as y's left child (y is the header, or x is set, or v.first < key(y), unless a hint w is given) else as its right child, fix the root/leftmost/rightmost links, rebalance, count it, return the iterator
// Leaf: ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJU?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJU?$pair@JJ@std@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00616F90, 203 bytes (+5 int3), thiscall `ret 14h` (this -> edi; the hidden
//   iterator result, x, y, &v and the hint w on the stack).
// Callees: malloc 0x00BFEA0E (`allocate(1)` folds to malloc(0x1C): 16-byte node base + the 12-byte value),
//   _Rb_global<bool>::_Rebalance(x, root&) 0x0042971D (static, __cdecl).
// Callers: nine sites in the same tree's insert_unique(v) 0x00617060 and insert_unique(hint, v) 0x00617D50 (the latter
//   is what map<long, pair<long,long> >::operator[] 0x00618DE0 calls).
// Label correction: the catalog `RBTree_Insert` is behavioural; the 0x1C-byte node with a signed key at +0x10 and an
//   8-byte mapped value is the map<long, pair<long,long> > that FableWin.pdb names for operator[] (CTCInventoryMap::
//   CreateMapMarkers' per-region counters); the body is STLport 4.x `_M_insert` verbatim.
// Layout: STLport `_Rb_tree` = { _M_header (node pointer) +0, _M_node_count +4, empty comparator +8 }; nodes =
//   _Rb_tree_node_base { _M_color +0, _M_parent +4, _M_left +8, _M_right +0xC } + the value (key +0x10, pair +0x14).
// Shape: speed TU (no pragma), the landed set<CCharString> `_M_insert` 0x004ABC70 with this tree's types: VC7.1 lays
//   the right arm out first, each arm's inline _M_create_node null-tests &node->_M_value_field and copies the three
//   value words through edx (STLport's explicit pair copy constructors).
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJU?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@U?$less@J@2@U?$allocator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJU?$pair@JJ@std@@@2@0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
typedef std::_Rb_tree<long, std::pair<const long, std::pair<long, long> >, std::_Select1st<std::pair<const long, std::pair<long, long> > >, std::less<long >, std::allocator<std::pair<const long, std::pair<long, long> > > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const long, std::pair<long, long> >&, std::_Rb_tree_node_base*);
