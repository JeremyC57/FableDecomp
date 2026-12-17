// std::_Deque_base::_M_initialize_map(size_t num_elements) -- STLport deque<CBezierCurve> map setup: max(8, nodes + 2) map slots, the node buffers malloc'd for the centred node range, start/finish cursors set
// Leaf: ?_M_initialize_map@?$_Deque_base@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@IAEXI@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009137F0, 183 bytes (192 with padding), __fastcall `ret 4`.
// Identity: STLport 4.6 _Deque_base<CBezierCurve, allocator<CBezierCurve> >::_M_initialize_map; called by the deque
//   constructions of the flying-thing path code (0x00913174, 0x00913A07, 0x00913C33). The catalog label
//   "CAIStateGroup_FlyingThingBase_AllocateCurveBuffer" is an autoname.
// Callees: malloc 0x00BFEA0E (the map, then one 0x60-byte buffer per node).
// Element: CBezierCurve (Ego_r.pdb, 48 bytes = four packed C3DVectors), the flight-path deque of CAIStateGroup_FlyingThingBase
//   (Ego_r.pdb AddRandomBezierCurveToPath / CalculatePrettyPath take `deque<CBezierCurve>&`); the AI bodies at 0x00912B8C,
//   0x00912D22, 0x009130AE call this TU's _M_push_back_aux_v 0x00913D60. STLport buffer = 128 / 48 = 2 elements (0x60 bytes).
// Layout (STLport 4.6 _Deque_base, 0x28 bytes): _M_start {cur, first, last, node} +0x00, _M_finish +0x10, _M_map +0x20,
//   _M_map_size +0x24 (the map/node allocator proxies).
// Shape: the STLport body verbatim: `(max)((size_t)_S_initial_map_size, nodes + 2)` through const references (the 8 is a
//   frame temporary, `lea eax,[esp+..]` picks the larger), allocator::allocate's `n != 0 ? malloc(n*4) : 0`, the inlined
//   _M_create_nodes loop (aligned head), _M_set_node's chained node/first/last stores, the finish cursor
//   `first + (n % 2) * 48`; members re-read through `this` after the stores.
#include <stddef.h>
extern "C" void* __cdecl malloc(size_t size);   // 0x00BFEA0E
extern "C" void __cdecl free(void* p);          // 0x00BFEA14

inline void* operator new(size_t, void* p) { return p; }

#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)

class CBezierCurve {                            // Ego_r.pdb, 48 bytes
public:
    C3DVector Point1;                           // +0x00
    C3DVector Point2;                           // +0x0C
    C3DVector Point3;                           // +0x18
    C3DVector Point4;                           // +0x24
};

namespace std {

struct __false_type {                           // STLport empty tag; a user ctor keeps the temporary store-free
    __false_type() { }
};

template <class _Tp> class allocator {          // STLport allocator over the CRT malloc/free
public:
    allocator() { }
    allocator(const allocator&) { }
    _Tp* allocate(size_t __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, size_t) { if (__p != 0) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};

template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }

template <class _Tp> struct _Deque_iterator_base {
    enum _Constants { _blocksize = 128, __buffer_size = (sizeof(_Tp) < (size_t)_blocksize ? ((size_t)_blocksize / sizeof(_Tp)) : size_t(1)) };
    typedef _Tp** _Map_pointer;
    _Tp* _M_cur;                                // +0x00
    _Tp* _M_first;                              // +0x04
    _Tp* _M_last;                               // +0x08
    _Map_pointer _M_node;                       // +0x0C
    _Deque_iterator_base() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) { }
    void _M_increment()
    {
        if (++_M_cur == _M_last) {
            _M_set_node(_M_node + 1);
            _M_cur = _M_first;
        }
    }
    void _M_set_node(_Map_pointer __new_node)
    {
        _M_last = (_M_first = *(_M_node = __new_node)) + ptrdiff_t(__buffer_size);
    }
};

template <class _Tp> struct _Nonconst_traits { };

template <class _Tp, class _Traits> struct _Deque_iterator : public _Deque_iterator_base<_Tp> {
    typedef _Deque_iterator<_Tp, _Traits> _Self;
    _Deque_iterator() { }
    _Deque_iterator(const _Self& __x) : _Deque_iterator_base<_Tp>(__x) { }
    _Tp& operator*() const { return *this->_M_cur; }
    _Self& operator++() { this->_M_increment(); return *this; }
};

template <class _Tp, class _Traits1, class _Traits2>
inline bool __fastcall operator!=(const _Deque_iterator<_Tp, _Traits1>& __x, const _Deque_iterator<_Tp, _Traits2>& __y)
{
    return __x._M_cur != __y._M_cur;
}

template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}

template <class _Tp> inline void _Destroy(_Tp* __first, _Tp* __last)
{
    for ( ; __first != __last; ++__first)
        _Destroy(__first);
}

template <class _Tp, class _Alloc> class _Deque_base {
public:
    typedef _Deque_iterator<_Tp, _Nonconst_traits<_Tp> > iterator;
    typedef _STLP_alloc_proxy<size_t, _Tp, _Alloc> _Alloc_proxy;
    typedef _STLP_alloc_proxy<_Tp**, _Tp*, allocator<_Tp*> > _Map_alloc_proxy;
    static size_t buffer_size() { return (size_t)_Deque_iterator_base<_Tp>::__buffer_size; }
    enum { _S_initial_map_size = 8 };
protected:
    void _M_initialize_map(size_t);
public:
    void _M_create_nodes(_Tp** __nstart, _Tp** __nfinish);

    iterator _M_start;                          // +0x00
    iterator _M_finish;                         // +0x10
    _Map_alloc_proxy _M_map;                    // +0x20
    _Alloc_proxy _M_map_size;                   // +0x24
};

template <class _Tp, class _Alloc>
void _Deque_base<_Tp, _Alloc>::_M_create_nodes(_Tp** __nstart, _Tp** __nfinish)
{
    _Tp** __cur;
    for (__cur = __nstart; __cur < __nfinish; ++__cur)
        *__cur = _M_map_size.allocate(buffer_size());
}

template <class _Tp, class _Alloc>
void _Deque_base<_Tp, _Alloc>::_M_initialize_map(size_t __num_elements)
{
    size_t __num_nodes = __num_elements / buffer_size() + 1;
    _M_map_size._M_data = (max)((size_t)_S_initial_map_size, __num_nodes + 2);
    _M_map._M_data = _M_map.allocate(_M_map_size._M_data);
    _Tp** __nstart = _M_map._M_data + (_M_map_size._M_data - __num_nodes) / 2;
    _Tp** __nfinish = __nstart + __num_nodes;
    _M_create_nodes(__nstart, __nfinish);
    _M_start._M_set_node(__nstart);
    this->_M_finish._M_set_node(__nfinish - 1);
    _M_start._M_cur = _M_start._M_first;
    this->_M_finish._M_cur = this->_M_finish._M_first + __num_elements % buffer_size();
}

template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val);   // 0x00913590 (out of line)

template <class _Tp, class _Alloc = allocator<_Tp> >
class deque : protected _Deque_base<_Tp, _Alloc> {
public:
    typedef _Tp value_type;
    typedef _Tp** _Map_pointer;
    void push_back(const value_type& __t)
    {
        if (this->_M_finish._M_cur != this->_M_finish._M_last - 1) {
            _Construct(this->_M_finish._M_cur, __t);
            ++this->_M_finish._M_cur;
        }
        else
            _M_push_back_aux_v(__t);
    }
    void clear();
    protected:
    void _M_push_back_aux_v(const value_type& __t);     // 0x00913D60
    public:
};

template <class _Tp, class _Alloc>
void deque<_Tp, _Alloc>::clear()
{
    for (_Map_pointer __node = this->_M_start._M_node + 1; __node < this->_M_finish._M_node; ++__node) {
        _Destroy(*__node, *__node + this->buffer_size());
        this->_M_map_size.deallocate(*__node, this->buffer_size());
    }
    if (this->_M_start._M_node != this->_M_finish._M_node) {
        _Destroy(this->_M_start._M_cur, this->_M_start._M_last);
        _Destroy(this->_M_finish._M_first, this->_M_finish._M_cur);
        this->_M_map_size.deallocate(this->_M_finish._M_first, this->buffer_size());
    }
    else
        _Destroy(this->_M_start._M_cur, this->_M_finish._M_cur);
    this->_M_finish = this->_M_start;
}

}

template void std::_Deque_base<CBezierCurve, std::allocator<CBezierCurve> >::_M_initialize_map(size_t);