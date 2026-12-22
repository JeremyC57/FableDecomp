// std::_Rb_tree<CCharString, pair<CCharString const, EGameAction>, ...>::operator=(const _Rb_tree&) -- STLport 4.6 _tree.c: unless self-assigned, clear, copy the source tree under the header, reset the leftmost and rightmost links and the count
// Leaf: ??4?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046EBE4, 115 bytes, size TU, thiscall `ret 4`.
// Identity: the tree of CPlayerGuiDef::GameActionValues, map<CCharString, EGameAction> at +0x940 (Ego_r.pdb); CPlayerGuiDef's assignment 0x0046CE2D calls the tree's operator= 0x0046EBE4 on it.
// Callees: clear 0x00453630, _M_copy 0x0046EC57.
// Form: explicit instantiation of the shared stlport/fable_map.h template, as the landed 0x00466152 of the map<long, CCharString> tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EGameAction.h"
namespace std {
template _Rb_tree<CCharString, pair<CCharString const, EGameAction>, _Select1st<pair<CCharString const, EGameAction> >, less<CCharString>, allocator<pair<CCharString const, EGameAction> > >& _Rb_tree<CCharString, pair<CCharString const, EGameAction>, _Select1st<pair<CCharString const, EGameAction> >, less<CCharString>, allocator<pair<CCharString const, EGameAction> > >::operator=(const _Rb_tree<CCharString, pair<CCharString const, EGameAction>, _Select1st<pair<CCharString const, EGameAction> >, less<CCharString>, allocator<pair<CCharString const, EGameAction> > >&);
}
