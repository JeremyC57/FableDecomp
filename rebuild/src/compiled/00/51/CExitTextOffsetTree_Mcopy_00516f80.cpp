// private: struct std::_Rb_tree_node<struct std::pair<class CCharString const, class C2DVector>> * __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, class C2DVector>, struct std::_Select1st<struct std::pair<class CCharString const, class C2DVector>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class C2DVector>>>::_M_copy(struct std::_Rb_tree_node<struct std::pair<class CCharString const, class C2DVector>> *, struct std::_Rb_tree_node<struct std::pair<class CCharString const, class C2DVector>> *)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00516F80.
// CExitTextOffsetTree::_M_copy(_Link_type x, _Link_type p) -- STLport _Rb_tree::_M_copy of map<CCharString, C2DVector>: structurally clone the subtree at x under parent p (right subtrees by recursion, the left spine by iteration)
// Leaf: ?_M_copy@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@2@PAU32@0@Z
//
// Retail 0x00516F80, 224 bytes, `ret 8` (thiscall; `this` is kept in the `push ecx` slot for the recursive calls).
// Callees: 0x00BFEA0E malloc (0x1c-byte nodes), 0x0099EC30 CCharString::CCharString(const CCharString&), itself.
// Callers: 0x00518E80 (the map copy constructor, called from CRegion::CRegion(const CRegion&) 0x0051A900) and 0x00517370
//   (the map's operator=; the landed source models it as CRetailTree_00516f80).
// Element: CRegion::MiniMapRegionExitTextOffsets (Ego_r.pdb map<CCharString, C2DVector>): node {color, parent, left,
//   right, key CCharString +0x10, C2DVector +0x14} = 0x1c bytes; the class name is descriptive (a non-template stand-in
//   for the STLport _Rb_tree instance).
// Shape: STLport 4.x verbatim: `top = _M_clone_node(x); top->_M_parent = p; if (x->_M_right) top->_M_right =
//   _M_copy(_S_right(x), top); p = top; x = _S_left(x); while (x) { y = _M_clone_node(x); p->_M_left = y; y->_M_parent =
//   p; if (x->_M_right) y->_M_right = _M_copy(_S_right(x), y); p = y; x = _S_left(x); } return top;` with
//   _M_clone_node / _M_create_node inline (the placement-new null test on node+0x10; no /EHsc, so no _STLP_UNWIND).
// Label: catalog "CCharStringTreeNode_DeepClone_Extended" (descriptive); the STLport name is _Rb_tree::_M_copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_node<std::pair<CCharString const, C2DVector> >* std::_Rb_tree<CCharString, std::pair<CCharString const, C2DVector>, std::_Select1st<std::pair<CCharString const, C2DVector> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, C2DVector> > >::_M_copy(std::_Rb_tree_node<std::pair<CCharString const, C2DVector> >*, std::_Rb_tree_node<std::pair<CCharString const, C2DVector> >*);
