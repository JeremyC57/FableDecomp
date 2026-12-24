// std::list<NPlayerGui::CDrawDamage::SDamageValue>::_M_create_node(const SDamageValue& __x) -- allocate a list node and copy the record into it
// Leaf: ?_M_create_node@?$list@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@IAEPAU?$_List_node@VSDamageValue@CDrawDamage@NPlayerGui@@@2@ABVSDamageValue@CDrawDamage@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065544C, 29 bytes, thiscall, `ret 4`.
// Identity (proven): its only caller is the list's insert(iterator, const value_type&) 0x00655AF3, called only by the
//   push_back 0x00655EB4 that NPlayerGui::CDrawDamage::AddDamageChange 0x006472B2 applies to its DamageValues list; Ego_r.pdb NPlayerGui::CDrawDamage::DamageValues is
//   list<NPlayerGui::CDrawDamage::SDamageValue> (a 12-byte record: the 0x14-byte node). The manifest's "std_allocate_and_copy_pair"
//   label is descriptive.
// Callees: malloc 0x00BFEA0E (the inline allocator).
// Shape (family M178, representative 0x0065544C): STLport 4.6 `_Node* __p = _M_node.allocate(1); _Construct(&__p->_M_data, __x);
//   return __p;` -- the placement copy null-tested, the record moved by three movsd. Size TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/NPlayerGui_CDrawDamage.h"
template std::_List_node<NPlayerGui::CDrawDamage::SDamageValue>* std::list<NPlayerGui::CDrawDamage::SDamageValue>::_M_create_node(const NPlayerGui::CDrawDamage::SDamageValue&);
