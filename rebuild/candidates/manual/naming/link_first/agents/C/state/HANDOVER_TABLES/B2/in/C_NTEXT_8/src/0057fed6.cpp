// std::_Rb_tree<unsigned long, pair<const unsigned long, V>, ...>::_M_upper_bound(const unsigned long&) const -- first node whose key is greater than k
// Leaf: ?_M_upper_bound@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBKJ@std@@@2@ABK@Z
// Retail: Fable.exe @ 0x0057FED6, 37 bytes, `ret 4`. The catalog label UInt_RBTreeFindLess describes it; the STLport name is _M_upper_bound: start from the header
//   (+0x00 of the tree), walk from the root (_M_parent +0x04), go left (+0x08) while k < key (+0x10, unsigned compare), else right (+0x0C).
// Form: as row 0x005D8446, the same template function; both files hold their own STLport templates. The mapped type does not reach the bytes, long stands for it.
#pragma optimize("s", on)                                 // size-optimised TU (unaligned start)
#include <stddef.h>

namespace std {
template <class _Tp> class allocator {
public:
    allocator() { }
};
template <class _Tp, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Tp _M_data;
};
template <class _T1, class _T2> struct pair {
    typedef _T1 first_type;
    typedef _T2 second_type;
    _T1 first;
    _T2 second;
};
template <class _Pair> struct _Select1st {
    const typename _Pair::first_type& operator()(const _Pair& __x) const { return __x.first; }
};
template <class _Tp> struct less {
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; }
};
struct _Rb_tree_node_base {
    bool                _M_color;                          // +0x00
    _Rb_tree_node_base* _M_parent;                         // +0x04
    _Rb_tree_node_base* _M_left;                           // +0x08
    _Rb_tree_node_base* _M_right;                          // +0x0C
};
template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;                                 // +0x10
};
template <class _Tp, class _Alloc> struct _Rb_tree_base {
    _STLP_alloc_proxy<_Rb_tree_node<_Tp>*, _Alloc> _M_header;   // +0x00
};
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
public:
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef _Rb_tree_node<_Value>* _Link_type;
    unsigned int _M_node_count;                            // +0x04
    _Compare     _M_key_compare;                           // +0x08
    _Link_type _M_root() const { return (_Link_type)this->_M_header._M_data->_M_parent; }
    static _Link_type _S_left(_Base_ptr __x) { return (_Link_type)__x->_M_left; }
    static _Link_type _S_right(_Base_ptr __x) { return (_Link_type)__x->_M_right; }
    static _Value& _S_value(_Base_ptr __x) { return ((_Link_type)__x)->_M_value_field; }
    static const _Key& _S_key(_Base_ptr __x) { return _KeyOfValue()(_S_value(__x)); }
private:   // STLport 4.6.2 _tree.h declares _M_upper_bound private (retail spelling: VC7.1 access letter A; STL1, ruling R7)
    _Link_type _M_upper_bound(const _Key& __k) const;
public:
};
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_Link_type _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_upper_bound(const _Key& __k) const
{
    _Link_type __y = this->_M_header._M_data;              // last node which is greater than __k
    _Link_type __x = _M_root();                            // current node
    while (__x != 0)
        if (_M_key_compare(__k, _S_key(__x)))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    return __y;
}
typedef unsigned long _MapKey;
typedef pair<const _MapKey, long > _MapValue;
typedef _Rb_tree<_MapKey, _MapValue, _Select1st<_MapValue>, less<_MapKey>, allocator<_MapValue> > _MapTree;
template _MapTree::_Link_type _MapTree::_M_upper_bound(const _MapKey&) const;
} // namespace std
