// std::_Deque_base<CComponent*>::_M_initialize_map(unsigned int) -- size and allocate the block map for n elements, create the blocks and point start/finish at them
// Leaf: ?_M_initialize_map@?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059AC9F, 150 bytes, `ret 4` (thiscall: num_elements).
// Callees: malloc @ 0x00BFEA0E (the map allocator's allocate, inline), _Deque_base::_M_create_nodes(nstart, nfinish)
// @ 0x0059AA43 (out of line). Only caller 0x0059AF1F (the deque constructor of the CFrontEndManager screen stack,
// next to the landed _M_increment 0x0059AAF9 / _M_decrement 0x0059AC41 / _M_pop_back_aux 0x0059AD35), hence CComponent*.
// Label: the catalog "String_InitializeBuffer" is wrong: the body is STLport 4.x `_Deque_base::_M_initialize_map`:
// num_nodes = n / 32 + 1, map_size = max(8, num_nodes + 2) through the const-reference `(max)` (the two temporaries
// in the frame, `lea` select), map = allocate(map_size), nstart = map + (map_size - num_nodes) / 2, nfinish =
// nstart + num_nodes, _M_create_nodes, start/finish `_M_set_node`, start.cur = start.first, finish.cur =
// finish.first + n % 32. No `_STLP_TRY` (exceptions off).
// Layout: _M_start +0x00, _M_finish +0x10 ({cur, first, last, node}), _M_map +0x20, _M_map_size +0x24 (both
// `_STLP_alloc_proxy` words).
// Shape: frame-pointer size TU (`leave`, `push 8 ; pop ecx`): `optimize("y", off)` + `optimize("s", on)`.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <stddef.h>

extern "C" void* __cdecl malloc(size_t size);   // 0x00BFEA0E

namespace NUISystem { class CComponent; }

namespace std {

FABLE_FORCEINLINE size_t __deque_buf_size(size_t n) { return n < 128 ? (128 / n) : 1; }

template <class _Tp> FABLE_FORCEINLINE const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

template <class _Tp> class allocator {
public:
    FABLE_FORCEINLINE _Tp* allocate(size_t __n, const void* = 0) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _Tp> struct _Deque_iterator {
    typedef _Tp** _Map_pointer;
    static size_t _S_buffer_size() { return __deque_buf_size(sizeof(_Tp)); }
    _Tp*         _M_cur;                                 // +0x00
    _Tp*         _M_first;                               // +0x04
    _Tp*         _M_last;                                // +0x08
    _Map_pointer _M_node;                                // +0x0c
    FABLE_FORCEINLINE void _M_set_node(_Map_pointer __new_node)
    {
        _M_last = (_M_first = *(_M_node = __new_node)) + ptrdiff_t(_S_buffer_size());
    }
};

template <class _Tp, class _Alloc = allocator<_Tp> > class _Deque_base {
public:
    enum { _S_initial_map_size = 8 };
    _Deque_iterator<_Tp>                                 _M_start;      // +0x00
    _Deque_iterator<_Tp>                                 _M_finish;     // +0x10
    _STLP_alloc_proxy<_Tp**, _Tp*, allocator<_Tp*> >     _M_map;        // +0x20
    _STLP_alloc_proxy<size_t, _Tp, allocator<_Tp> >      _M_map_size;   // +0x24
protected:
    void _M_initialize_map(size_t __num_elements);
public:
protected:
    void _M_create_nodes(_Tp** __nstart, _Tp** __nfinish);              // 0x0059AA43
public:
};

template <class _Tp, class _Alloc>
void _Deque_base<_Tp, _Alloc>::_M_initialize_map(size_t __num_elements)
{
    size_t __num_nodes = __num_elements / __deque_buf_size(sizeof(_Tp)) + 1;

    _M_map_size._M_data = (max)((size_t)_S_initial_map_size, __num_nodes + 2);
    _M_map._M_data = _M_map.allocate(_M_map_size._M_data);

    _Tp** __nstart = _M_map._M_data + (_M_map_size._M_data - __num_nodes) / 2;
    _Tp** __nfinish = __nstart + __num_nodes;

    _M_create_nodes(__nstart, __nfinish);
    _M_start._M_set_node(__nstart);
    _M_finish._M_set_node(__nfinish - 1);
    _M_start._M_cur = _M_start._M_first;
    _M_finish._M_cur = _M_finish._M_first + __num_elements % __deque_buf_size(sizeof(_Tp));
}

template class _Deque_base<NUISystem::CComponent*>;

}
