// std::vector<CEngineGraphic>::erase(CEngineGraphic* first, CEngineGraphic* last) -- STLport range erase of the 14-byte engine graphic vector: slide the tail down over [first, last), drop the vacated end, return first
// Leaf: ?erase@?$vector@VCEngineGraphic@@V?$allocator@VCEngineGraphic@@@std@@@std@@QAEPAVCEngineGraphic@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EA40B, 59 bytes, `ret 8` (thiscall).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Caller: vector<CEngineGraphic>::resize 0x004EA3C3 (`if (n < size()) erase(begin() + n, end()); else insert(end(), n - size(), x);`).
// Shape: STLport `pointer i = __copy_ptrs(last, _M_finish, first, _TrivialAss()); _Destroy(i, _M_finish); _M_finish = i; return first;` with everything
//   inlined: the non-POD __copy_ptrs counts `n = (finish - last) / 14` implicit 14-byte assignments, the trivial destructor loop vanishes. Size
//   code: `#pragma optimize("s", on)` (`push 0Eh ; pop esi ; idiv esi`); the helpers are forced inline (the size code would call them).
#include "fable_compiler.h"
#pragma optimize("s", on)

#include "engine/CEngineGraphic.h"
namespace std {
struct __false_type { };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class T> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
};
template <class _RandomAccessIter, class _OutputIter, class _Distance>
FABLE_FORCEINLINE _OutputIter __copy(_RandomAccessIter first, _RandomAccessIter last, _OutputIter result,
                                 const random_access_iterator_tag&, _Distance*)
{
    for (_Distance n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
template <class _Tp>
FABLE_FORCEINLINE _Tp* __copy_ptrs(const _Tp* first, const _Tp* last, _Tp* result, const __false_type&)
{
    return __copy(first, last, result, random_access_iterator_tag(), (int*)0);
}
template <class _Tp> FABLE_FORCEINLINE void _Destroy(_Tp* p) { p->~_Tp(); }
template <class _ForwardIter>
FABLE_FORCEINLINE void __destroy_aux(_ForwardIter first, _ForwardIter last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
template <class _Tp> FABLE_FORCEINLINE void _Destroy(_Tp* first, _Tp* last)
{
    typedef typename __type_traits<_Tp>::has_trivial_destructor _Trivial_destructor;
    __destroy_aux(first, last, _Trivial_destructor());
}
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    typedef typename __type_traits<T>::has_trivial_assignment_operator _TrivialAss;
    T* _M_start;                                // +0x00
    T* _M_finish;                               // +0x04
    T* _M_end_of_storage;                       // +0x08
    T* erase(T* first, T* last)
    {
        T* i = __copy_ptrs(last, _M_finish, first, _TrivialAss());
        _Destroy(i, _M_finish);
        _M_finish = i;
        return first;
    }
};
template CEngineGraphic* vector<CEngineGraphic>::erase(CEngineGraphic* first, CEngineGraphic* last);
}
