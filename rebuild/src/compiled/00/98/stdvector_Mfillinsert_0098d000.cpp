// std::vector::_M_fill_insert(pointer position, size_type n, const value_type& x) -- (vector<const CVertexShaderConstantLayout*>) STLport insert of n copies of a 4-byte POD: memmove the tail inside the spare capacity, else grow through the __true_type _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@PBVCVertexShaderConstantLayout@@V?$allocator@PBVCVertexShaderConstantLayout@@@std@@@std@@QAEXPAPBVCVertexShaderConstantLayout@@IABQBV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098D000, 288 bytes (body 0x114 + int3 padding), thiscall `ret 0Ch`.
// Identity (agentDEF61 2026-12-08, run fill): element `const CVertexShaderConstantLayout*`, was the placeholder `CUnprovenElement_0098cde0*`. Ego_r.pdb CShaderRenderManager +0x0C `CArray<const CVertexShaderConstantLayout*> VertexShaderConstantLayouts` (a vector<const CVertexShaderConstantLayout*>; Ego_r / FableWin list the vector's own members); every retail caller of its resize 0x0098D870 passes that member (`lea ecx,[esi+0Ch]` at 0x0098AD40 / 0x0098B258 / 0x0098B2A0) or is the resize(n) wrapper 0x0098DA70, and binder 0x0098ACF0 already binds 0x0098D870 as vector<const CVertexShaderConstantLayout*>::resize. No PDB set has the fill instance: its spelling is the template's (as fillnav1's CSurface).
//   Family G001 (12 byte-identical bodies, one COMDAT per element type: the binary keeps 12 identical copies, so the
//   linker did not fold them and each address is exactly one instantiation). The manifest label "std_vector_Resize" is
//   propagated/behavioural; the body is STLport 4.6 `vector<_Tp>::_M_fill_insert` verbatim.
// Callees: memmove 0x00BFEAE6 (the __true_type __uninitialized_copy / __copy_backward_ptrs via __copy_trivial and
//   __copy_trivial_backward), fill<const CVertexShaderConstantLayout**, const CVertexShaderConstantLayout*> 0x0098C120 (`__fastcall`, `ret 4`), _M_insert_overflow(.., const __true_type&, ..)
//   0x0098CDE0 (protected, as in STLport 4.6; atend defaulted false: `push 0`).
// Shape: the inline uninitialized_fill_n -> __uninitialized_fill_n(__true_type) -> fill_n loop of a 4-byte value becomes
//   `rep stosd`; fill is a same-TU noinline `__fastcall` body under auto_inline(off) (retail calls it out of line).
//   VC7.1 homes x_copy in the dead `n` argument slot, elems_after in the dead `pos` slot and n * 4 in the dead `&x`
//   slot; the overflow call's empty __true_type temporary reuses the `&x` slot after x is loaded.
class CVertexShaderConstantLayout;
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int size);   // 0x00BFEAE6

namespace std {
struct __true_type { __true_type() { } };

template <class _Tp> class allocator {
public:
    allocator() { }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

inline void* __copy_trivial(const void* __first, const void* __last, void* __result)
{
    return (__last == __first) ? __result :
        ((char*)memmove(__result, __first, ((const char*)__last - (const char*)__first))) +
        ((const char*)__last - (const char*)__first);
}

inline void* __copy_trivial_backward(const void* __first, const void* __last, void* __result)
{
    const int _Num = (const char*)__last - (const char*)__first;
    return (_Num > 0) ? memmove((char*)__result - _Num, __first, _Num) : __result;
}

template <class _InputIter, class _ForwardIter>
inline _ForwardIter __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result,
                                         const __true_type&)
{
    return (_ForwardIter)__copy_trivial(__first, __last, __result);
}

template <class _BidirectionalIter1, class _BidirectionalIter2>
inline _BidirectionalIter2 __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                _BidirectionalIter2 __result, const __true_type&)
{
    return (_BidirectionalIter2)__copy_trivial_backward(__first, __last, __result);
}

template <class _OutputIter, class _Size, class _Tp>
inline _OutputIter fill_n(_OutputIter __first, _Size __n, const _Tp& __val)
{
    for ( ; __n > 0; --__n, ++__first)
        *__first = __val;
    return __first;
}

template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __true_type&)
{
    return fill_n(__first, __n, __x);
}

template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{
    return __uninitialized_fill_n(__first, __n, __x, __true_type());
}

#pragma auto_inline(off)
template <class _ForwardIter, class _Tp>
__declspec(noinline) void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val)
{                                                                                 // 0x0098C120
    for ( ; __first != __last; ++__first)
        *__first = __val;
}
#pragma auto_inline(on)

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    typedef __true_type _TrivialAss;
    typedef __true_type _IsPODType;
protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __true_type&, size_type __fill_len,
                            bool __atend = false);                               // 0x0098CDE0
public:
    void _M_fill_insert(pointer __position, size_type __n, const _Tp& __x);
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(pointer __position, size_type __n, const _Tp& __x)
{
    if (__n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= __n) {
            _Tp __x_copy = __x;
            const size_type __elems_after = this->_M_finish - __position;
            pointer __old_finish = this->_M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, _TrivialAss());
                fill(__position, __position + __n, __x_copy);
            } else {
                uninitialized_fill_n(this->_M_finish, __n - __elems_after, __x_copy);
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        } else
            _M_insert_overflow(__position, __x, _IsPODType(), __n);
    }
}

template void vector<const CVertexShaderConstantLayout* >::_M_fill_insert(const CVertexShaderConstantLayout**, unsigned int, const CVertexShaderConstantLayout* const&);
}