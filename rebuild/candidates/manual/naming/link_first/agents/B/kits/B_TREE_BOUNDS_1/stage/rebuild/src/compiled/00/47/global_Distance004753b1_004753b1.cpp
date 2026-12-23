// Leaf: ??$distance@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@0@0@Z
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment declared only (0x004292C0)
#include "stlport/fable_map.h"
#pragma optimize("s", on)
class CCharString;
namespace std {
typedef pair<const CCharString, long> _MapValue;
typedef _Rb_tree_iterator<_MapValue, _Nonconst_traits<_MapValue> > _MapIterator;
template <class _InputIterator> int __cdecl distance(const _InputIterator& first, const _InputIterator& last)
{
    _Rb_tree_node_base* node = first._M_node;
    _Rb_tree_node_base* end = last._M_node;
    int n = 0;
    while (node != end) {
        node = (_Rb_tree_node_base*)_Rb_global<bool>::_M_increment(node);
        ++n;
    }
    return n;
}
template int __cdecl distance<_MapIterator>(const _MapIterator&, const _MapIterator&);
}
