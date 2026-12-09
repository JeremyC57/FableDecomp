// std::__destroy_aux(CStaticMapGenerationVisibiilityInfo::CMapDesc* first, CStaticMapGenerationVisibiilityInfo::CMapDesc* last, const __false_type&) -- STLport range destroy for the world map's visibility descriptors: run each CMapDesc's destructor (its set<long> VisibleMaps: erase every node, reset the header, free the header node)
// Leaf: ??$__destroy_aux@PAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051AC70, 114 bytes, /Gr algorithm TU written as explicit __fastcall: first in
//   ecx, last in edx (spilled to the pushed-ecx frame word and reloaded after the inner loop), the tag reference on the stack, `ret 4`.
// Identity (acctB_b12a17, NFB14): the element is CStaticMapGenerationVisibiilityInfo::CMapDesc = { std::set<long> VisibleMaps } (Ego_r.pdb
//   layout; Ego_r ??1CMapDesc@CStaticMapGenerationVisibiilityInfo@@QAE@XZ and _Destroy_range<allocator<CMapDesc> >, FableWin ??1 / ??4 CMapDesc
//   and vector<CMapDesc>::resize / clear; no PDB set has a vector of set<long>). Its tree erase is the set<long> _M_erase 0x004A9CB0 (bound by
//   0x00519100), not the unsigned-long 0x004CF810 that the set<unsigned long> range destroy 0x00AE76E0 calls. Callers: CWorldMap::
//   BuildStaticMapGenerationVisibilityInfo 0x00507070 (0x005073BA / 0x0050744A, info.Maps), and the vector<CMapDesc> members
//   _M_insert_overflow 0x0051C470, resize 0x0051D030, ~vector 0x0051BAC0, erase 0x0051C0D0, clear 0x0051C7C0, _Destroy 0x0051BA80 / 0x0051B520.
// Spelling: STLport 4.6 (EXTRA_RULES 2026-11-20); retail's spelling `Visibiility` (both PDB sets). Was the made-up
//   ?DestroyRange_Tree_0051ac70@@YIXPAUCRetailTree_erase004a9cb0@@0UCRetailAllocator@@@Z.
// Callees: the recursive _Rb_tree<long>::_M_erase 0x004A9CB0, free 0x00BFEA14.
// Shape: STLport 4.6 `for (; first != last; ++first) _Destroy(&*first);` with ~CMapDesc / ~set / `~_Rb_tree() { clear(); }` and
//   `~_Rb_tree_base() { deallocate(header, 1); }` inline. _M_erase's body is in the TU, so VC7.1 inlines its outer
//   `while (x != 0) { _M_erase(right(x)); y = left(x); deallocate(x, 1); x = y; }` level and calls itself out of line for the right subtrees.
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E (not called here)
extern "C" void __cdecl free(void* p);                      // 0x00BFEA14

namespace std {
struct __false_type { __false_type() { } };

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    template <class _Tp1> allocator(const allocator<_Tp1>&) { }
    _Tp* allocate(unsigned int __n, const void* = 0) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};

template <class _Tp> struct less {
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; }
};
template <class _Tp> struct _Identity {
    const _Tp& operator()(const _Tp& __x) const { return __x; }
};

struct _Rb_tree_node_base {
    typedef _Rb_tree_node_base* _Base_ptr;
    bool      _M_color;                                     // +0x00 (false = red)
    _Base_ptr _M_parent;                                    // +0x04
    _Base_ptr _M_left;                                      // +0x08
    _Base_ptr _M_right;                                     // +0x0C
};
template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;                                  // +0x10
};

template <class _Tp, class _Alloc> struct _Rb_tree_base {
    typedef _Rb_tree_node<_Tp> _Node;
    typedef _Alloc allocator_type;
    _STLP_alloc_proxy<_Node*, _Node, allocator<_Node> > _M_header;
    _Rb_tree_base(const allocator_type& __a) : _M_header(allocator<_Node>(__a), (_Node*)0)
    {
        _M_header._M_data = _M_header.allocate(1);
    }
    ~_Rb_tree_base() { _M_header.deallocate(_M_header._M_data, 1); }
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc = allocator<_Value> >
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
public:
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef _Rb_tree_node<_Value>* _Link_type;
    typedef _Alloc allocator_type;
    unsigned int _M_node_count;
    _Compare _M_key_compare;

    protected:
    _Base_ptr& _M_root() const { return this->_M_header._M_data->_M_parent; }
    public:
    protected:
    _Base_ptr& _M_leftmost() const { return this->_M_header._M_data->_M_left; }
    public:
    protected:
    _Base_ptr& _M_rightmost() const { return this->_M_header._M_data->_M_right; }
    public:
private:
    void _M_erase(_Link_type __x);                                                             // 0x004A9CB0 for long (body below)
public:
    private:
    void _M_empty_initialize()
    {
        this->_M_header._M_data->_M_color = false;
        _M_root() = 0;
        _M_leftmost() = this->_M_header._M_data;
        _M_rightmost() = this->_M_header._M_data;
    }
    public:
    _Rb_tree(const _Compare& __comp, const allocator_type& __a)
        : _Rb_tree_base<_Value, _Alloc>(__a), _M_node_count(0), _M_key_compare(__comp)
    {
        _M_empty_initialize();
    }
        ~_Rb_tree() { clear(); }
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase((_Link_type)_M_root());
            _M_leftmost() = this->_M_header._M_data;
            _M_root() = 0;
            _M_rightmost() = this->_M_header._M_data;
            _M_node_count = 0;
        }
    }
};

template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> >
class set {
public:
    typedef _Rb_tree<_Key, _Key, _Identity<_Key>, _Compare, _Alloc> _Rep_type;
    _Rep_type _M_t;
    set() : _M_t(_Compare(), _Alloc()) { }
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
void _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_erase(_Link_type __x)
{
    // erase without rebalancing
    while (__x != 0) {
        _M_erase((_Link_type)__x->_M_right);
        _Base_ptr __y = __x->_M_left;
        this->_M_header.deallocate(__x, 1);
        __x = (_Link_type)__y;
    }
}

// DEF69: __fastcall, the /Gr default of this TU (as __destroy_aux below): the pick-any copy is then retail's out-of-line _Destroy<CMapDesc> at 0x00519F50.
template <class _Tp> inline void __fastcall _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }

template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
}

class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member
        std::set<long> VisibleMaps;                        // +0x00
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc TMapDesc_0051ac70;
template void __fastcall std::__destroy_aux<TMapDesc_0051ac70*>(TMapDesc_0051ac70*, TMapDesc_0051ac70*, const std::__false_type&);