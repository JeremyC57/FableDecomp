// std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >::operator++() -- step to the in-order successor, return *this
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00429CFB, 17 bytes, thiscall; size code: push the node, call _Rb_global<bool>::_M_increment 0x004292C0, store, return this.
// Identity: STLport 4.6 _tree.h. The name is the one the caller 0x0041E6D3 already binds here; the class is NUISystem::CUIState in the PDBs.
#pragma optimize("s", on)
#include "stlport/fable_map.h"

namespace NUISystem { class CUIState; }

template std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >&
    std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >::operator++();
