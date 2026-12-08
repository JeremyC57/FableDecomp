// std::vector<C3DClothRenderVertex>::resize(unsigned int __new_size, const C3DClothRenderVertex& __x) -- shrink by erasing the tail, or grow by filling copies of x at the end
// Leaf: ?resize@?$vector@VC3DClothRenderVertex@@V?$allocator@VC3DClothRenderVertex@@@std@@@std@@QAEXIABVC3DClothRenderVertex@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE7830, 76 bytes, thiscall, `ret 8`.
// Identity (agentDEF61 2026-12-08, run fill): element `C3DClothRenderVertex` (by value), was the placeholder enum `CUnprovenEnum4_00ae4fe0`. Ego_r.pdb CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices` (C3DClothRenderVertex: class, 4 bytes, two unsigned short); CParticleProgram::ReadFromFile 0x00AE3C30 (`RenderVertices.resize(no_render_verts)`) already binds the resize 0x00AE7830 as vector<C3DClothRenderVertex>::resize(n, const T&), the only other caller 0x00AE7AFA is the unmanifested one-argument resize(n) 0x00AE7AF0 (passes its own stack word, the empty C3DClothRenderVertex() ctor), the landed overflow 0x00AE6B80's self is already vector<C3DClothRenderVertex>::_M_insert_overflow, and FableWin.pdb has ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z.
// Callees: vector<C3DClothRenderVertex>::_M_fill_insert(pointer, size_type, const value_type&) 0x00AE6F90.
// Shape (family M168, representative 0x00619000): STLport 4.6 `if (__new_size < size()) erase(begin() + __new_size, end());
//   else insert(end(), __new_size - size(), __x);` -- erase is `__copy_ptrs(__last, _M_finish, __first, __false_type())` (the
//   counted __copy loop inline: a class has no __type_traits specialisation), a no-op destroy, `_M_finish = __i`. Speed TU.
#include "engine/C3DClothRenderVertex.h"            // Ego_r.pdb class C3DClothRenderVertex (4 bytes), the shared header
namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { };
template <class _RandomAccessIter, class _OutputIter, class _Distance>
inline _OutputIter __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class _Tp> inline _Tp* __copy_ptrs(const _Tp* __first, const _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator> inline void __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}
template <class _Tp> class allocator { public: allocator() { } };
template <class _Tp, class _Alloc> class _STLP_alloc_proxy : public _Alloc { public: _Tp _M_data; };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    typedef _Tp* iterator;
    typedef unsigned int size_type;
    typedef __false_type _TrivialAss;
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;
    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    size_type size() const { return size_type(_M_finish - _M_start); }
    iterator erase(iterator __first, iterator __last)
    {
        _Tp* __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss());
        _Destroy(__i, _M_finish);
        _M_finish = __i;
        return __first;
    }
    void _M_fill_insert(iterator __pos, size_type __n, const _Tp& __x);   // 0x00AE6F90
    void insert(iterator __pos, size_type __n, const _Tp& __x) { _M_fill_insert(__pos, __n, __x); }
    void resize(size_type __new_size, const _Tp& __x)
    {
        if (__new_size < size())
            erase(begin() + __new_size, end());
        else
            insert(end(), __new_size - size(), __x);
    }
};
}
template void std::vector<C3DClothRenderVertex>::resize(unsigned int, const C3DClothRenderVertex&);