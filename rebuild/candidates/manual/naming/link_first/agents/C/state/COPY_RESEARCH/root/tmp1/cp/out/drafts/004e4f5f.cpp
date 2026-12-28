// std::_Rb_tree<long, pair<long const, float>, _Select1st<pair<long const, float> >, less<long >, allocator<pair<long const, float> > >::_M_copy(x, p) -- STLport 4.6 _tree.c structural copy: clone x (_M_create_node 0x004E4FEF, colour copied,
//   children cleared) under parent p, recurse into each right subtree, walk the left spine iteratively; returns the cloned top
// Leaf: ?_M_copy@?$_Rb_tree@JU?$pair@$$CBJM@std@@U?$_Select1st@U?$pair@$$CBJM@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJM@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBJM@std@@@2@PAU32@0@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's inline _Construct inside _M_create_node: retail expands it (the flag of the _M_create_node home rows); without the
//   flag the copy of _M_create_node in this unit calls _Construct (32 bytes, home 34). The leaf's bytes are the same with and without it.
// Inline-budget: FABLE_FORCEINLINE _M_clone_node (overlay opt-in FABLE_RETAIL_STLP_TREE_MCOPY_BODY) -- retail expands it at both
//   clone sites (call _M_create_node, then the colour / child stores in place); VC7.1 /Os calls it out of line, also under
//   /d2inlS20 (NF61 hand-proof on 0x00432AA8: 115 v 144 bytes both ways).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E4F5F, 144 bytes, frame-pointer size TU (`optimize("s",on)`),
//   thiscall `ret 8`; `this` parks in the `push ecx` frame word for the two _M_create_node calls.
// NF61 (round 7, q10608): the private STLport member (AAE), an explicit instantiation of stlport/fable_map.h _M_copy (overlay opt-in
//   FABLE_RETAIL_STLP_TREE_MCOPY_BODY: STLport's _M_clone_node + _M_copy text, exceptions off) for the instance whose _M_create_node
//   0x004E4FEF it calls (re-authored by NF61 on the spelling NF58's _M_insert 0x004E51F6 binds; types proven there from the Ego_r.pdb member
//   and the node size); the value-type declarations are that row's. Was the stand-in `CRetailTree_004e4fef::Copy` (which bound the stand-in
//   `CRetailTree_004e4fef::Buynode`). Descriptive-by-library (retail is STLport 4.6; both PDBs are Dinkumware builds).
// No optimize("y", off): under /Oy + optimize("s") VC7.1 gives this function its ebp frame by itself (same bytes), and the copy of _M_create_node stays the
//   frameless body of its home.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "stlport/fable_map.h"

namespace std {
template _Rb_tree_node<pair<long const, float> >* _Rb_tree<long, pair<long const, float>, _Select1st<pair<long const, float> >, less<long >, allocator<pair<long const, float> > >::_M_copy(_Rb_tree_node<pair<long const, float> >*, _Rb_tree_node<pair<long const, float> >*);
}
