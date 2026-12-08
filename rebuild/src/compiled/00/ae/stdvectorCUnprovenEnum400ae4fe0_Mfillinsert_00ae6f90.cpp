// std::vector<C3DClothRenderVertex>::_M_fill_insert(pointer position, size_type n, const value_type& x) -- STLport fill-insert of n copies at position: shift in place when the capacity suffices (x copied first), else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VC3DClothRenderVertex@@V?$allocator@VC3DClothRenderVertex@@@std@@@std@@QAEXPAVC3DClothRenderVertex@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE6F90, 272 bytes, thiscall, `ret 0Ch`.
// Identity (agentDEF61 2026-12-08, run fill): element `C3DClothRenderVertex` (by value), was the placeholder enum `CUnprovenEnum4_00ae4fe0`. Ego_r.pdb CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices` (C3DClothRenderVertex: class, 4 bytes, two unsigned short); CParticleProgram::ReadFromFile 0x00AE3C30 (`RenderVertices.resize(no_render_verts)`) already binds the resize 0x00AE7830 as vector<C3DClothRenderVertex>::resize(n, const T&), the only other caller 0x00AE7AFA is the unmanifested one-argument resize(n) 0x00AE7AF0 (passes its own stack word, the empty C3DClothRenderVertex() ctor), the landed overflow 0x00AE6B80's self is already vector<C3DClothRenderVertex>::_M_insert_overflow, and FableWin.pdb has ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z.
// Callees: __uninitialized_copy 0x00AE4DE0 (twice), fill 0x00AE4FC0 (twice), uninitialized_fill_n 0x00AE4FE0 (K076),
//   _M_insert_overflow 0x00AE6B80; the free helpers are __fastcall (first ecx, second edx).
// Shape (family K079, representative 0x00411F10): STLport vector.c `_M_fill_insert` verbatim -- the landed vector<CComplexNumber>
//   0x00A4A3D0 with __copy_backward_ptrs inlined (its counted loop sits in the body) for a 4-byte element without a
//   __type_traits specialisation (__false_type); x_copy lives in the dead x slot.
inline void* operator new(unsigned int, void* p) { return p; }
#include "engine/C3DClothRenderVertex.h"            // Ego_r.pdb class C3DClothRenderVertex (4 bytes), the shared header
namespace std {

struct __false_type { __false_type() { } };
struct input_iterator_tag { input_iterator_tag() { } };
struct forward_iterator_tag : public input_iterator_tag { forward_iterator_tag() { } };
struct bidirectional_iterator_tag : public forward_iterator_tag { bidirectional_iterator_tag() { } };
struct random_access_iterator_tag : public bidirectional_iterator_tag { random_access_iterator_tag() { } };

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last,
                                                                  _ForwardIter __result, const __false_type&)
{                                                                                              // 0x00AE4DE0
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{                                                                                              // 0x00AE4FE0
    return __uninitialized_fill_n(__first, __n, __x, __false_type());
}

template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
inline _BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                                     _BidirectionalIter __result, const random_access_iterator_tag&,
                                                     _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}

template <class _BidirectionalIter1, class _BidirectionalIter2>
inline _BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                           _BidirectionalIter2 __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

template <class _ForwardIter, class _Tp>
__declspec(noinline) void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val)
{                                                                                              // 0x00AE4FC0
    for (; __first != __last; ++__first)
        *__first = __val;
}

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
protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);                                             // 0x00AE6B80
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
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, __false_type());
                this->_M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, __false_type());
                fill(__position, __position + __n, __x_copy);
            }
            else {
                uninitialized_fill_n(this->_M_finish, __n - __elems_after, __x_copy);
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, __false_type());
                this->_M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        }
        else
            _M_insert_overflow(__position, __x, __false_type(), __n);
    }
}

typedef C3DClothRenderVertex _Elem;
template void vector<_Elem>::_M_fill_insert(_Elem*, unsigned int, const _Elem&);

} // namespace std