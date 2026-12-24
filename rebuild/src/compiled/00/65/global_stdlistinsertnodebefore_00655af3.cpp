// public: struct std::_List_iterator<class NPlayerGui::CDrawDamage::SDamageValue, struct std::_Nonconst_traits<class NPlayerGui::CDrawDamage::SDamageValue>> __thiscall std::list<class NPlayerGui::CDrawDamage::SDamageValue, class std::allocator<class NPlayerGui::CDrawDamage::SDamageValue>>::insert(struct std::_List_iterator<class NPlayerGui::CDrawDamage::SDamageValue, struct std::_Nonconst_traits<class NPlayerGui::CDrawDamage::SDamageValue>>, class NPlayerGui::CDrawDamage::SDamageValue const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655AF3.
// Leaf: ?insert@?$list@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE?AU?$_List_iterator@VSDamageValue@CDrawDamage@NPlayerGui@@U?$_Nonconst_traits@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@2@U32@ABVSDamageValue@CDrawDamage@NPlayerGui@@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/NPlayerGui_CDrawDamage.h"
#pragma optimize("s", on)
template std::list<NPlayerGui::CDrawDamage::SDamageValue>::iterator std::list<NPlayerGui::CDrawDamage::SDamageValue>::insert(std::list<NPlayerGui::CDrawDamage::SDamageValue>::iterator, const NPlayerGui::CDrawDamage::SDamageValue&);
