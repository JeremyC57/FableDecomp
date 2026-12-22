// std::_Rb_tree<CCharString, pair<CCharString const, EGameAction>, ...>::_M_copy(x, p) -- STLport 4.6 _tree.c: clone the subtree x under the parent p, right subtrees by recursion, the left spine in a loop
// Leaf: ?_M_copy@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@PAU32@0@Z
// Flags: /Oa /d2inlS20
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046EC57, 144 bytes, frame-pointer size TU, thiscall `ret 8`.
// Identity: the tree of CPlayerGuiDef::GameActionValues, map<CCharString, EGameAction> at +0x940 (Ego_r.pdb); CPlayerGuiDef's assignment 0x0046CE2D calls the tree's operator= 0x0046EBE4 on it.
// Caller: operator= 0x0046EBE4. Callees: _M_create_node 0x0046ECE7, itself.
// Form: explicit instantiation of the shared stlport/fable_map.h template, as the landed 0x004661C5 of the map<long, CCharString> tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EGameAction.h"
namespace std {
template _Rb_tree_node<pair<CCharString const, EGameAction> >* _Rb_tree<CCharString, pair<CCharString const, EGameAction>, _Select1st<pair<CCharString const, EGameAction> >, less<CCharString>, allocator<pair<CCharString const, EGameAction> > >::_M_copy(_Rb_tree_node<pair<CCharString const, EGameAction> >*, _Rb_tree_node<pair<CCharString const, EGameAction> >*);
}
