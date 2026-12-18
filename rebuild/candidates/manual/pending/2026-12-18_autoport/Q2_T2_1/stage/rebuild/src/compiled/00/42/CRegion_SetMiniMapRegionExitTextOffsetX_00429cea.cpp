// std::_Rb_tree_iterator<std::pair<const CCharString, unsigned long>, std::_Nonconst_traits<...> >::operator++() -- step to the in-order
//   successor through _Rb_global<bool>::_M_increment and return *this
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00429CEA, /Os thiscall: push the node, call the cdecl _M_increment, `pop ecx`, store, return this.
// Identity: STLport 4.6 _tree.h `_Self& operator++() { _M_increment(); return *this; }` (base _M_increment calls
//   _Rb_global<bool>::_M_increment). reloc_bindings binds this spelling -> 0x00429CEA from the landed caller 0x0041E6D3
//   NUISystem::CManager::Action (its map<CCharString, unsigned long>). The landed `T::Fixup` and its catalog label were placeholders.
// Shape: the caller's TU is /Os (`#pragma optimize("s", on)` at its head, as here); explicit instantiation emits the header's inline
//   member as its own COMDAT.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree_iterator<std::pair<const CCharString, unsigned long>, std::_Nonconst_traits<std::pair<const CCharString, unsigned long> > >&
    std::_Rb_tree_iterator<std::pair<const CCharString, unsigned long>, std::_Nonconst_traits<std::pair<const CCharString, unsigned long> > >::operator++();
