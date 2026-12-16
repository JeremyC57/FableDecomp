// _Rb_tree<unsigned long, pair<const unsigned long, CCountedPointer<C3DAnimation2>>>::_M_insert(x, y, v, w) -- link a new node holding v under parent y (left or right by the hint and key order), then rebalance
// Leaf: ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@2@0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2C4E0, 211 bytes, `ret 14h` (hidden iterator pointer + x, y, &v, w). Nine
//   call sites in the tree's insert_unique(v) 0x00A2C5C0 and insert_unique(hint, v) 0x00A2CCF0, which serves
//   map::operator[] 0x00A2D810 from CMeshDataBank's BuildAnimationInstance (0x00A26BDE, map at CAnimationData+0x1C).
//   The catalog label "std_set_insert" is descriptive.
// Identity: the tree under C3DAnimationInfo::CAnimationData::Animations (Ego_r.pdb: map<unsigned long,
//   CCountedPointer<C3DAnimation2>>); node 0x1C = header 0x10 + key + CCountedPointer (Data, Info) whose copy addrefs
//   CCPPointerInfo::RefCount (+0). Rebalance is STLport's static _Rb_global<bool>::_Rebalance (cdecl, 0x0042971D).
// Shape: STLport 4.6 `_Rb_tree::_M_insert` verbatim: the right-link arm laid out first, placement-new null test on the
//   value field, `++_M_node_count` as load/inc/store; the iterator has a user copy constructor, so it returns through
//   the hidden pointer.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@2@0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class C3DAnimation2;
#include "engine/CCountedPointer.h"
typedef std::_Rb_tree<unsigned long, std::pair<const unsigned long, CCountedPointer<C3DAnimation2> >, std::_Select1st<std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > >, std::less<unsigned long >, std::allocator<std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const unsigned long, CCountedPointer<C3DAnimation2> >&, std::_Rb_tree_node_base*);
