// std::_Rb_tree_iterator<std::pair<const long, long>, std::_Nonconst_traits<std::pair<const long, long> > >::operator++() -- step to the in-order successor, return *this
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059299D, 17 bytes, thiscall; size TU: push the node, call the cdecl _Rb_global<bool>::_M_increment 0x004292C0, store, return this.
// Identity: STLport 4.6 _tree.h; the caller CGameScriptInterface::WorldUpdate 0x006E75C0 walks ScriptTimers, a map<long, long> (Ego_r.pdb).
#pragma optimize("s", on)
#include "stlport/fable_map.h"

template std::_Rb_tree_iterator<std::pair<const long, long>, std::_Nonconst_traits<std::pair<const long, long> > >&
    std::_Rb_tree_iterator<std::pair<const long, long>, std::_Nonconst_traits<std::pair<const long, long> > >::operator++();
