// std::vector<CDateAndTime>::_M_fill_insert(CDateAndTime* position, size_t n, const CDateAndTime& x) -- STLport fill-insert of n copies of x: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048608C, 224 bytes, `ret 0Ch`.
// Identity: callers are vector<CDateAndTime>::resize(n, x) (0x004861F7, call 0x00486234; its own caller resize(n)
// 0x0048623F builds the value with CDateAndTime::CDateAndTime 0x009E9AB0, and is called from CTCInGameMenu
// GetFileNameList and CFrontEndManager GetSavedGameNames) and a tail jump at 0x004861BE. Ego_r.pdb CDateAndTime is 28
// bytes (Year, Month, Day, Hour, Minute, Second, Millisecond) = the 7-dword record copied here; the earlier
// CDateAndTime label is 24 bytes in the PDB.
// Callees (all `__fastcall` STLport helpers, first in ecx, second in edx): __uninitialized_copy(first, last, result,
// const __false_type&) @ 0x0040DED0, __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x0040DF00,
// __copy_backward(first, last, result, const random_access_iterator_tag&, int*) @ 0x00485372, fill(first, last,
// x) @ 0x0048521A (all landed); vector::_M_insert_overflow(position, x, const __false_type&, n, atend) @ 0x004125A0.
// Shape: STLport 4.x `_M_fill_insert` verbatim for a 28-byte record (STLport has no type traits for it, so every
// helper takes the `__false_type` path): `_Tp __x_copy = __x;` (a `rep movsd` of 7 dwords into the frame), the
// elems_after / n comparison, `__copy_backward_ptrs` inlined to the counted `__copy_backward(..., (int*)0)`, the
// public 3-argument `uninitialized_fill_n` in the second arm. Both arms start with the tag push, which VC7.1
// hoists above the `jbe`; the two final fill calls are tail-merged; old_finish reuses the dead `x` slot and every
// empty tag lives in the high byte of the `position` slot (`lea [ebp+0Bh]`, which needs the same-TU helper
// bodies below). Size TU: cl chooses the ebp frame itself.
// Leaf: _M_fill_insert
// Naming wave 28 (family d3): the grow-insert 0x004125A0 is the protected STLport member (IAE; DECISIONS_W27 D3, the
//   own row's spelling ?_M_insert_overflow@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@IAEXPAVCDateAndTime@@ABV3@ABU__false_type@2@I_N@Z).
//   Was public (QAE).
#include "fable_compiler.h"
#include "engine/CDateAndTime.h"
#pragma optimize("s", on)
#include <new>

namespace std {

struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

// The out-of-line helpers with the STLport bodies of their own rows, as inline specialisations (pick-any copies of 0x0040DED0, 0x0040DF00,
// 0x00485372, 0x0048521A). With them visible VC7.1 homes every tag temporary over the high byte of the live `position` slot, as retail.
// The first two are speed code in Fable.exe, the last two size code: the pragmas round them give each copy its home's mode.
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result,
                                             const __false_type&);
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&);
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                              _BidirectionalIter __result, const random_access_iterator_tag&,
                                              _Distance*);
template <class _ForwardIter, class _Tp>
void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val);

#ifdef _MSC_VER
#pragma optimize("", on)
#endif
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <> inline
CDateAndTime* __fastcall __uninitialized_copy<CDateAndTime*, CDateAndTime*>(CDateAndTime* __first, CDateAndTime* __last,
                                                   CDateAndTime* __result, const __false_type&)       // 0x0040DED0
{
    CDateAndTime* __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <> inline
CDateAndTime* __fastcall __uninitialized_fill_n<CDateAndTime*, unsigned int, CDateAndTime>(CDateAndTime* __first,
                                                     unsigned int __n, const CDateAndTime& __x, const __false_type&)    // 0x0040DF00
{
    CDateAndTime* __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <> inline
CDateAndTime* __fastcall __copy_backward<CDateAndTime*, CDateAndTime*, int>(CDateAndTime* __first, CDateAndTime* __last,
                                              CDateAndTime* __result, const random_access_iterator_tag&,
                                              int*)                                                         // 0x00485372
{
    for (int __n = int(__last - __first); __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <> inline
void __fastcall fill<CDateAndTime*, CDateAndTime>(CDateAndTime* __first, CDateAndTime* __last, const CDateAndTime& __x)  // 0x0048521A
{
    for (; __first != __last; ++__first)
        *__first = __x;
}

inline CDateAndTime* __copy_backward_ptrs(CDateAndTime* __first, CDateAndTime* __last,
                                                      CDateAndTime* __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

inline CDateAndTime* uninitialized_fill_n(CDateAndTime* __first, unsigned int __n,
                                                      const CDateAndTime& __x)
{
    return __uninitialized_fill_n(__first, __n, __x, __false_type());
}

template <class _Tp> class allocator;

template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    typedef _Tp* pointer;
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;

protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, unsigned int __fill_len,
                            bool __atend = false);                                                           // 0x004125A0
public:
    void _M_fill_insert(pointer __position, unsigned int __n, const _Tp& __x);
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(pointer __position, unsigned int __n, const _Tp& __x)
{
    if (__n != 0) {
        if ((unsigned int)(_M_end_of_storage - _M_finish) >= __n) {
            _Tp __x_copy = __x;
            const unsigned int __elems_after = _M_finish - __position;
            pointer __old_finish = _M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(_M_finish - __n, _M_finish, _M_finish, __false_type());
                _M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, __false_type());
                fill(__position, __position + __n, __x_copy);
            }
            else {
                uninitialized_fill_n(_M_finish, __n - __elems_after, __x_copy);
                _M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, _M_finish, __false_type());
                _M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        }
        else
            _M_insert_overflow(__position, __x, __false_type(), __n);
    }
}

template void vector<CDateAndTime>::_M_fill_insert(CDateAndTime*, unsigned int, const CDateAndTime&);

}
