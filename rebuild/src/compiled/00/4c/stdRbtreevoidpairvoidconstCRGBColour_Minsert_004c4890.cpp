// std::_Rb_tree<void*, pair<void* const, CRGBColour>, ...>::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- STLport: link a new tint-colour node left or right of y, fix the header links, rebalance, count it
// Leaf: ?_M_insert@?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCRGBColour@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCRGBColour@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAXVCRGBColour@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C4890, length 208 bytes (194 + int3 padding), `ret 14h` (hidden iterator result, x, y, v, w).
// Identity: the tree behind CTCGraphicAppearance::TintColours (+0x18, map<void*, CRGBColour>): the landed SetTintColour
// 0x004C00B0 calls its operator[] 0x004C5890, which calls insert_unique(hint) 0x004C4D50, which calls this row (and
// insert_unique(v) 0x004C4960 does too). The catalog "ListNode_InsertCombatAnimation" is a propagated label.
// Callees: malloc @ 0x00BFEA0E, _Rb_tree::_M_create_node(const value_type&) @ 0x004C41D0 (thiscall, the right-hand
// site only), _Rb_global<bool>::_Rebalance(node, root&) @ 0x0042971D (__cdecl).
// Shape: STLport 4.x _M_insert. VC7.1 inlined _M_create_node at the left-hand site and called the out-of-line copy at
// the right-hand site (the per-function inline budget; GOTCHAS "Retail inlines only one of two push_backs"), so the left
// site uses a __forceinline copy of the node build and the right one the declared member. Keys compare unsigned (`jb`).
// The 4-byte CRGBColour (Ego_r.pdb: union of B,G,R,A bytes) copies through Set(R, G, B, A) (as landed 0x00B1FE80): a
// memberwise copy ctor gives a different byte order and register choice.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCRGBColour@@@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAXVCRGBColour@@@2@0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CRGBColour {                                           // Ego_r.pdb, 4 bytes
public:
    unsigned char B, G, R, A;
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    CRGBColour(const CRGBColour& other) { Set(other.R, other.G, other.B, other.A); }
};
typedef std::_Rb_tree<void*, std::pair<void* const, CRGBColour>, std::_Select1st<std::pair<void* const, CRGBColour> >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<void* const, CRGBColour>&, std::_Rb_tree_node_base*);
