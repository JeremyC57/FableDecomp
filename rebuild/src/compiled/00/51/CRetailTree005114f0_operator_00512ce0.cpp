// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::operator=(const _Rb_tree&) -- STLport 4.6 _tree.c tree assignment for set<long>: clear, copy the comparator, then reset to an empty header or _M_copy the source root and recompute leftmost / rightmost / count
// Leaf: ??4?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00512CE0, 178 bytes, thiscall `ret 4`.
// Identity (NFB14 mapdesc; coordinator ruling R-NFB13-3): the set<long> tree's operator= -- it erases through 0x004A9CB0 (the set<long>
//   _M_erase, bound ?_M_erase@?$_Rb_tree@JJ... by 0x00519100) and copies through 0x005114F0 (self: the set<long> _M_copy). Retail's set<long>
//   operator= 0x00514210 and the CMapDesc operator= 0x00515660 are 19-byte wrappers of it; fill / __copy / __copy_backward over CMapDesc*
//   (0x00517060 / 0x005171B0 / 0x00517430) and CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070 call it directly. The body is
//   byte-identical (relocations masked) to the landed set<unsigned long> tree operator= 0x00AD3720, whose model this row reuses with long.
//   STLport spelling (EXTRA_RULES 2026-11-20). Was the made-up ??4CRetailTree_005114f0@@QAEAAU0@ABU0@@Z; the K spelling the table bound
//   here (witness 0x00517060) is 0x00AD3720's.
// Callees: _Rb_tree<long>::_M_erase 0x004A9CB0 (clear's top level), _Rb_tree<long>::_M_copy 0x005114F0.
namespace std {
template <class _Tp> struct _Identity { };
template <class _Tp> struct less { };
template <class _Tp> class allocator { };

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

struct _Rb_tree_node_base {
    typedef _Rb_tree_node_base* _Base_ptr;
    char      _M_color;                              // +0x00
    _Base_ptr _M_parent;                             // +0x04
    _Base_ptr _M_left;                               // +0x08
    _Base_ptr _M_right;                              // +0x0C
    static _Base_ptr _S_minimum(_Base_ptr __x) { while (__x->_M_left != 0) __x = __x->_M_left; return __x; }
    static _Base_ptr _S_maximum(_Base_ptr __x) { while (__x->_M_right != 0) __x = __x->_M_right; return __x; }
};

template <class _Value>
struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;                           // +0x10
};

template <class _Tp, class _Alloc>
struct _Rb_tree_base {
    _STLP_alloc_proxy<_Rb_tree_node_base*, _Rb_tree_node<_Tp>, allocator<_Rb_tree_node<_Tp> > > _M_header;   // +0x00
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
public:
    typedef _Rb_tree_node<_Value>* _Link_type;
    unsigned int _M_node_count;                      // +0x04
    _Compare     _M_key_compare;                     // +0x08
    protected:
    _Link_type& _M_root() const { return (_Link_type&)this->_M_header._M_data->_M_parent; }
    public:
    protected:
    _Link_type& _M_leftmost() const { return (_Link_type&)this->_M_header._M_data->_M_left; }
    public:
    protected:
    _Link_type& _M_rightmost() const { return (_Link_type&)this->_M_header._M_data->_M_right; }
    public:
    static _Link_type _S_minimum(_Link_type __x) { return (_Link_type)_Rb_tree_node_base::_S_minimum(__x); }
    static _Link_type _S_maximum(_Link_type __x) { return (_Link_type)_Rb_tree_node_base::_S_maximum(__x); }
private:
    _Link_type _M_copy(_Link_type __x, _Link_type __p);   // 0x005114F0
private:
    void _M_erase(_Link_type __x);                   // 0x004A9CB0
public:
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase(_M_root());
            _M_leftmost() = (_Link_type)this->_M_header._M_data;
            _M_root() = 0;
            _M_rightmost() = (_Link_type)this->_M_header._M_data;
            _M_node_count = 0;
        }
    }
    _Rb_tree& operator=(const _Rb_tree& __x);
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>&
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::operator=(const _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>& __x)
{
    if (this != &__x) {
        clear();
        _M_node_count = 0;
        _M_key_compare = __x._M_key_compare;
        if (__x._M_root() == 0) {
            _M_root() = 0;
            _M_leftmost() = (_Link_type)this->_M_header._M_data;
            _M_rightmost() = (_Link_type)this->_M_header._M_data;
        }
        else {
            _M_root() = _M_copy(__x._M_root(), (_Link_type)this->_M_header._M_data);
            _M_leftmost() = _S_minimum(_M_root());
            _M_rightmost() = _S_maximum(_M_root());
            _M_node_count = __x._M_node_count;
        }
    }
    return *this;
}

typedef _Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> > _CLongSetTree;
template _CLongSetTree& _CLongSetTree::operator=(const _CLongSetTree&);   // emit just this member
}
