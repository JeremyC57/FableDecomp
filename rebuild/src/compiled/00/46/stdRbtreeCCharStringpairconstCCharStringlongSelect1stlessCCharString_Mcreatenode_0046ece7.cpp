// std::_Rb_tree<CCharString, pair<CCharString const, EGameAction>, ...>::_M_create_node(const value_type& x) -- STLport 4.6: allocate one 0x18-byte node and copy-construct the value into it
// Leaf: ?_M_create_node@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@ABU?$pair@$$CBVCCharString@@W4EGameAction@@@2@@Z
// Flags: /d2inlS20
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046ECE7, 46 bytes, size TU, thiscall `ret 4`; `this` is not read.
// Identity: the tree of CPlayerGuiDef::GameActionValues, map<CCharString, EGameAction> at +0x940 (Ego_r.pdb); CPlayerGuiDef's assignment 0x0046CE2D calls the tree's operator= 0x0046EBE4 on it.
// Callers: _M_copy 0x0046EC57 (twice) and _M_insert 0x004759AD (twice). Callees: malloc 0x00BFEA0E, CCharString(const CCharString&) 0x0099EC30.
// Form: explicit instantiation of the shared stlport/fable_map.h template, as the landed 0x00466255 of the map<long, CCharString> tree.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EGameAction.h"
namespace std {
template _Rb_tree_node<pair<CCharString const, EGameAction> >* _Rb_tree<CCharString, pair<CCharString const, EGameAction>, _Select1st<pair<CCharString const, EGameAction> >, less<CCharString>, allocator<pair<CCharString const, EGameAction> > >::_M_create_node(const pair<CCharString const, EGameAction>&);
}
