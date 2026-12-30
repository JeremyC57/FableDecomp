#ifndef FABLE_STLPORT_CUISTATE_MAP_SIZE_H
#define FABLE_STLPORT_CUISTATE_MAP_SIZE_H
// std::map<unsigned long, NUISystem::CUIState> (NUISystem::CComponent::States) with the size code of its homes, for a file that is built for speed and expands these
// functions: _Rb_tree_base(alloc) 0x0042AC52, _Rb_tree(compare, alloc) 0x0042B72B, map() 0x0042BF35, _M_erase 0x0042A1B6, clear 0x0042ABE1, ~_Rb_tree 0x0042B755.
// The texts are those of stlport/fable_map.h. VC7.1 gives a template member the mode at the end of the file, an explicit specialization the mode at its own place.
// Include it after fable_map.h's switches, before the first use of the map and before any optimize pragma of the row (it ends with optimize("", on)).
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
typedef pair<const unsigned long, NUISystem::CUIState> CUIStateSizePair;
typedef allocator<CUIStateSizePair> CUIStateSizeAllocator;
typedef _Rb_tree_base<CUIStateSizePair, CUIStateSizeAllocator> CUIStateSizeTreeBase;
typedef _Rb_tree<unsigned long, CUIStateSizePair, _Select1st<CUIStateSizePair>, less<unsigned long>, CUIStateSizeAllocator> CUIStateSizeTree;
template<> inline CUIStateSizeTreeBase::_Rb_tree_base(const CUIStateSizeAllocator&)
    : _M_header(allocator<_Rb_tree_node<CUIStateSizePair> >(), (_Rb_tree_node<CUIStateSizePair>*)0)
{
    _M_header._M_data = _M_header.allocate(1);
}
template<> inline void CUIStateSizeTree::_M_erase(_Rb_tree_node<CUIStateSizePair>* x)
{
    while (x != 0) {
        _M_erase(static_cast<_Rb_tree_node<CUIStateSizePair>*>(x->_M_right));
        _Rb_tree_node<CUIStateSizePair>* y = static_cast<_Rb_tree_node<CUIStateSizePair>*>(x->_M_left);
        _Destroy(&x->_M_value_field);
        this->_M_header.deallocate(x, 1);
        x = y;
    }
}
template<> inline void CUIStateSizeTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<_Rb_tree_node<CUIStateSizePair>*>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = 0;
        this->_M_header._M_data->_M_right = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
template<> inline CUIStateSizeTree::~_Rb_tree() { clear(); }
template<> inline CUIStateSizeTree::_Rb_tree(const less<unsigned long>& compare, const CUIStateSizeAllocator& alloc)
    : CUIStateSizeTreeBase(alloc), _M_node_count(0), _M_key_compare(compare) { _M_empty_initialize(); }
template<> inline map<unsigned long, NUISystem::CUIState>::map() : _M_t(less<unsigned long>(), CUIStateSizeAllocator()) { }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
