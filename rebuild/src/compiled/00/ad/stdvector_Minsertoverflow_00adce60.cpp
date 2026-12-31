// std::vector::_M_insert_overflow(CVertexGroupBlock* position, const CVertexGroupBlock& x, const __false_type&, unsigned int fill_len, bool atend) -- grow a vertex-group block vector into a size + max(size, n) block with x inserted fill_len times at position
// Leaf: ?_M_insert_overflow@?$vector@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@IAEXPAVCVertexGroupBlock@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADCE60, 243 bytes, thiscall `ret 14h`.
// Identity: the 0x18-byte element is Ego_r.pdb CVertexGroupBlock { vector<unsigned long> Groups; map<unsigned long,
//   long> GroupToIndexMap; } -- the fill_len == 1 copy calls the vector<unsigned long> copy constructor 0x00535470 and
//   the tree copy constructor 0x00A96E40 at +0xC, and the helpers are the landed CVertexGroupBlock
//   __uninitialized_copy<T*, T*> 0x00ADC330, __uninitialized_fill_n 0x00ADC3B0 and __destroy_aux 0x00ADC190 (whose
//   notes already name this caller). The catalog's "vector_insert" is descriptive.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14 and the five above.
// NF273 (2026-11-22): the local CVertexGroupBlock model now declares its destructor (??1CVertexGroupBlock@@QAE@XZ, retail 0x00A96DA0,
//   Ego_r.pdb 0x00BD5B30 + FableWin.pdb; the landed self row's leaf) instead of letting VC7.1 emit the implicit one. The HEAD object defined a
//   19-byte pick-any copy of that symbol (calls to the out-of-line ~map / ~vector) that differed from its owner's 84 bytes; the copy is gone
//   and the three helper references bind 0x00A96DA0's body. The leaf's bytes and relocations are unchanged (RELOCATION_MATCH).
// Shape: byte twin of vector<QuadricOptimiserInternals::COptimisedSubMesh>::_M_insert_overflow 0x00AD83D0 (this
//   chunk): STLport 4.6 verbatim with the copy/fill/destroy helpers as same-TU bodies (each `__false_type()`
//   tag homed on the `atend` slot), CVertexGroupBlock's implicit copy constructor inline (vector copy constructor, then
//   map's out-of-line copy constructor 0x00A96E40).
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int count);   // 0x00BFEAE6
extern "C" void __cdecl free(void* p);                // 0x00BFEA14

inline void* operator new(unsigned int, void* p) { return p; }

namespace std {

struct __false_type { __false_type() { } };

template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }

// The helpers' real bodies (landed 0x00ADC330 / 0x00ADC3B0 / 0x00ADC190) sit in this TU as in retail; VC7.1
// keeps the calls and, seeing the bodies, homes each __false_type() tag on the dead `atend` slot. They expand the block's copy
// constructor (vector copy with malloc / memmove), the single x copy calls 0x00535470.
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{                                                                                              // 0x00ADC330
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{                                                                                              // 0x00ADC3B0
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // landed row 0x00ADC190

template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}

inline void* __copy_trivial(const void* __first, const void* __last, void* __result)
{
    return (__last == __first) ? __result
        : ((char*)memmove(__result, __first, ((const char*)__last - (const char*)__first))) + ((const char*)__last - (const char*)__first);
}

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
    _Vector_base(unsigned int __n, const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0)
    {
        _M_start = _M_end_of_storage.allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + __n;
    }
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    _Alloc get_allocator() const { return _Alloc(); }
    vector(const vector<_Tp, _Alloc>& __x)                 // 0x00535470 (used here for the POD groups only: __true_type copy)
        : _Vector_base<_Tp, _Alloc>(__x.size(), __x.get_allocator())
    {
        this->_M_finish = (_Tp*)__copy_trivial(__x._M_start, __x._M_finish, this->_M_start);
    }
    ~vector();                                            // out of line
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    public:
    protected:
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    public:
    protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);
    public:
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&,
                                             size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = __new_start;
    __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
    // handle insertion
    if (__fill_len == 1) {
        _Construct(__new_finish, __x);
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        // copy remainder
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}

template <class _Tp> struct less {
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; }
};
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
template <class _Pair> struct _Select1st {
    const typename _Pair::first_type& operator()(const _Pair& __x) const { return __x.first; }
};
struct _Rb_tree_node_base;

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree {
public:
    _STLP_alloc_proxy<_Rb_tree_node_base*, _Rb_tree_node_base, _Alloc> _M_header;   // +0x00
    unsigned int _M_node_count;                                                      // +0x04
    _Compare     _M_key_compare;                                                     // +0x08
    _Rb_tree(const _Rb_tree& __x);
    ~_Rb_tree();
};

template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > >
class map {
public:
    typedef pair<const _Key, _Tp> value_type;
    typedef _Rb_tree<_Key, value_type, _Select1st<value_type>, _Compare, _Alloc> _Rep_type;
    _Rep_type _M_t;
    map(const map& __x);                                    // 0x00A96E40
};

}   // namespace std

class CVertexGroupBlock {                                   // Ego_r.pdb, 0x18 bytes in retail
public:
    std::vector<unsigned long>    Groups;                  // +0x00
    std::map<unsigned long, long> GroupToIndexMap;         // +0x0C
    ~CVertexGroupBlock();                                   // 0x00A96DA0 (declaration only)
};

template void std::vector<CVertexGroupBlock>::_M_insert_overflow(CVertexGroupBlock*, const CVertexGroupBlock&,
                                                               const std::__false_type&, unsigned int, bool);
