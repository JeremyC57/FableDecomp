// Leaf: ?erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEIABVCCharString@@@Z
#pragma optimize("s", on)

class CCharString;

namespace std {
template <class T1, class T2> struct pair {
    T1 first;                                       // +0x00
    T2 second;                                      // +0x04
    pair(const T1& a, const T2& b) : first(a), second(b) { }
};
struct _Rb_tree_node_base {
    bool                _M_color;                   // +0x00
    _Rb_tree_node_base* _M_parent;                  // +0x04
    _Rb_tree_node_base* _M_left;                    // +0x08
    _Rb_tree_node_base* _M_right;                   // +0x0C
};
template <class T> class allocator;
template <class T> struct less;
template <class P> struct _Select1st;
template <class V> struct _Nonconst_traits;
template <class Value, class Traits> struct _Rb_tree_iterator {
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator(_Rb_tree_node_base* x) : _M_node(x) { }
    _Rb_tree_iterator(const _Rb_tree_iterator<Value, Traits>& it) : _M_node(it._M_node) { }
};

template <class InputIter> int __cdecl distance(const InputIter& first, const InputIter& last);   // 0x004753B1

template <class Key, class Value, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
public:
    typedef _Rb_tree_iterator<Value, _Nonconst_traits<Value> > iterator;
    _Rb_tree_node_base* _M_header;                  // +0x00
    unsigned int        _M_node_count;              // +0x04
    pair<iterator, iterator> equal_range(const Key& k);   // 0x00475453
    void erase(iterator first, iterator last);            // 0x004753D4
    unsigned int erase(const Key& x)
    {
        pair<iterator, iterator> p = equal_range(x);
        unsigned int n = distance(p.first, p.second);
        erase(p.first, p.second);
        return n;
    }
};

typedef pair<const CCharString, long> _MapValue;
template unsigned int _Rb_tree<CCharString, _MapValue, _Select1st<_MapValue>, less<CCharString>, allocator<_MapValue> >::erase(const CCharString& x);
}
