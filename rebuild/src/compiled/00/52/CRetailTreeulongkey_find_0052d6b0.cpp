// std::_Rb_tree<unsigned long, std::pair<const unsigned long, NUISystem::CUIState>, ...>::find(const unsigned long&) const -- STLport find, _M_find expanded
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Const_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052D6B0.
// Identity: caller is the landed const method CChangingStateComponent::GetState 0x0052CEE0 (?GetState@CChangingStateComponent@NUISystem@@UBEPBVCUIState@2@K@Z) on its CUIState map.
// Form of the landed 0x00AD25D0.
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
typedef std::pair<const unsigned long, NUISystem::CUIState> CStateEntry;
typedef std::_Rb_tree<unsigned long, CStateEntry, std::_Select1st<CStateEntry>, std::less<unsigned long>, std::allocator<CStateEntry> > CStateTree;
// Fidelity: scaffolding, not retail: the lookup, written here so that the unit's unused copy of it is built for size, as the home 0x0042A82B is; find itself is built for speed.
#pragma optimize("s", on)
template<> template<> FABLE_FORCEINLINE std::_Rb_tree_node<CStateEntry>* CStateTree::_M_find<unsigned long>(const unsigned long& key) const
{
    _Link_type y = this->_M_header._M_data;
    _Link_type x = _M_root();
    while (x != 0)
        if (!_M_key_compare(_S_key(x), key))
            y = x, x = _S_left(x);
        else
            x = _S_right(x);
    if (y == this->_M_header._M_data || _M_key_compare(key, _S_key(y)))
        y = this->_M_header._M_data;
    return y;
}
#pragma optimize("", on)
template CStateTree::const_iterator CStateTree::find(const unsigned long&) const;
