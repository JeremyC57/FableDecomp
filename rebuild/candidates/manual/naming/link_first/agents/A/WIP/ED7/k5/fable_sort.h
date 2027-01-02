#ifndef FABLE_STLPORT_FABLE_SORT_H
#define FABLE_STLPORT_FABLE_SORT_H
// sort(first, last, comp) of STLport and everything below it (_algo.c, _heap.c, _algobase.h), as plain templates without noinline or __forceinline, for a file that holds a whole sort.
// Source: we have no copy of STLport 4.6. The bodies follow landed rows: the sort of CWideString, 0x00496EE0 to 0x004977D0 (sixteen rows), and the same functions behind the switches of
// stlport/fable_containers.h (0x006A3E00, 0x00807250, 0x00808AA0, 0x004E1D68, 0x0077F190). In the sort of CWideString, VC7.1 (/O2 /Gr) expands and calls the helpers of this text as
// Fable.exe does, and writes them in the order in which they stand there.
// Beside stlport/fable_containers.h: that header has forms of the same functions, one by one, behind switches. Only one of the two may give them to a file; the #error below sees to it.
// The calling convention is spelled out, because retail compiled these files with /Gr. A file that reads this header sets FABLE_RETAIL_STLP_SORT_FASTCALL before its first #include.
#if defined(FABLE_RETAIL_STLP_ANIMATION_SORT) || defined(FABLE_RETAIL_STLP_SORT_INTERNALS) || defined(FABLE_RETAIL_STLP_SORT_INLINE) || \
    defined(FABLE_RETAIL_STLP_SORT_FASTCALL_BODY) || defined(FABLE_RETAIL_STLP_SORT2_CHARSTRING_PASS32) || defined(FABLE_RETAIL_STLP_INTROSORT_LOOP) || \
    defined(FABLE_RETAIL_STLP_PARTIAL_SORT_BODY) || defined(FABLE_RETAIL_STLP_INSERTION_SORT_BODY) || defined(FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY) || \
    defined(FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY) || defined(FABLE_RETAIL_STLP_HEAP) || defined(FABLE_RETAIL_STLP_DECAL_HEAP) || \
    defined(FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23) || defined(FABLE_RETAIL_STLP_SORT_HEAP_BODY) || defined(FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22) || \
    defined(FABLE_RETAIL_STLP_POP_HEAP_AUX_FASTCALL_BODY) || defined(FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY) || defined(FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY) || \
    defined(FABLE_RETAIL_STLP_VECTOR_SWAP) || defined(FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD)
#error stlport/fable_sort.h holds the whole sort: a sort or heap switch of stlport/fable_containers.h would give a second form
#endif
#ifndef FABLE_RETAIL_STLP_SORT_FASTCALL
#error stlport/fable_sort.h needs FABLE_RETAIL_STLP_SORT_FASTCALL, set before the first #include
#endif
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {
template <class _Size>
inline _Size FABLE_FASTCALL __lg(_Size __n)
{
    _Size __k;
    for (__k = 0; __n != 1; __n >>= 1) ++__k;
    return __k;
}
template <class _Tp, class _Compare>
const _Tp& FABLE_FASTCALL __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
template <class _Tp>
inline void FABLE_FASTCALL swap(_Tp& __a, _Tp& __b)
{
    _Tp __tmp = __a;
    __a = __b;
    __b = __tmp;
}
template <class _ForwardIter1, class _ForwardIter2>
inline void FABLE_FASTCALL iter_swap(_ForwardIter1 __a, _ForwardIter2 __b)
{
    swap(*__a, *__b);
}
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
inline _BidirectionalIter FABLE_FASTCALL __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last, _BidirectionalIter __result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _RandomAccessIter, class _BidirectionalIter>
inline _BidirectionalIter FABLE_FASTCALL __copy_backward_ptrs(_RandomAccessIter __first, _RandomAccessIter __last, _BidirectionalIter __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);
}
template <class _BidirectionalIter1, class _BidirectionalIter2>
inline _BidirectionalIter2 FABLE_FASTCALL copy_backward(_BidirectionalIter1 __first, _BidirectionalIter1 __last, _BidirectionalIter2 __result)
{
    return __copy_backward_ptrs(__first, __last, __result, __false_type());
}
template <class _RandomAccessIter, class _Distance, class _Tp, class _Compare>
void FABLE_FASTCALL __push_heap(_RandomAccessIter __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp)
{
    _Distance __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __val)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __val;
}
template <class _RandomAccessIter, class _Distance, class _Tp, class _Compare>
void FABLE_FASTCALL __adjust_heap(_RandomAccessIter __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp)
{
    _Distance __topIndex = __holeIndex;
    _Distance __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    __push_heap(__first, __holeIndex, __topIndex, __val, __comp);
}
template <class _RandomAccessIter, class _Tp, class _Compare, class _Distance>
inline void FABLE_FASTCALL __pop_heap(_RandomAccessIter __first, _RandomAccessIter __last, _RandomAccessIter __result, _Tp __val, _Compare __comp, _Distance*)
{
    *__result = *__first;
    __adjust_heap(__first, _Distance(0), _Distance(__last - __first), __val, __comp);
}
template <class _RandomAccessIter, class _Tp, class _Compare>
inline void FABLE_FASTCALL __pop_heap_aux(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    __pop_heap(__first, __last - 1, __last - 1, _Tp(*(__last - 1)), __comp, (ptrdiff_t*)0);
}
template <class _RandomAccessIter, class _Compare>
inline void FABLE_FASTCALL pop_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    __pop_heap_aux(__first, __last, (typename iterator_traits<_RandomAccessIter>::value_type*)0, __comp);
}
template <class _RandomAccessIter, class _Compare, class _Tp, class _Distance>
void FABLE_FASTCALL __make_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp, _Tp*, _Distance*)
{
    if (__last - __first < 2) return;
    _Distance __len = __last - __first;
    _Distance __parent = (__len - 2) / 2;
    while (true) {
        __adjust_heap(__first, __parent, __len, _Tp(*(__first + __parent)), __comp);
        if (__parent == 0) return;
        __parent--;
    }
}
template <class _RandomAccessIter, class _Compare>
inline void FABLE_FASTCALL make_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    __make_heap(__first, __last, __comp, (typename iterator_traits<_RandomAccessIter>::value_type*)0, (ptrdiff_t*)0);
}
template <class _RandomAccessIter, class _Compare>
void FABLE_FASTCALL sort_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    while (__last - __first > 1)
        pop_heap(__first, __last--, __comp);
}
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter FABLE_FASTCALL __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot, _Compare __comp)
{
    while (true) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        iter_swap(__first, __last);
        ++__first;
    }
}
template <class _RandomAccessIter, class _Tp, class _Compare>
void FABLE_FASTCALL __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    _RandomAccessIter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}
template <class _RandomAccessIter, class _Tp, class _Compare>
inline void FABLE_FASTCALL __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    if (__comp(__val, *__first)) {
        copy_backward(__first, __last, __last + 1);
        *__first = __val;
    }
    else
        __unguarded_linear_insert(__last, __val, __comp);
}
template <class _RandomAccessIter, class _Compare>
void FABLE_FASTCALL __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last) return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, typename iterator_traits<_RandomAccessIter>::value_type(*__i), __comp);
}
template <class _RandomAccessIter, class _Tp, class _Compare>
void FABLE_FASTCALL __unguarded_insertion_sort_aux(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    for (_RandomAccessIter __i = __first; __i != __last; ++__i)
        __unguarded_linear_insert(__i, _Tp(*__i), __comp);
}
template <class _RandomAccessIter, class _Compare>
inline void FABLE_FASTCALL __unguarded_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    __unguarded_insertion_sort_aux(__first, __last, (typename iterator_traits<_RandomAccessIter>::value_type*)0, __comp);
}
template <class _RandomAccessIter, class _Compare>
void FABLE_FASTCALL __final_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__last - __first > 16) {                                  // __stl_threshold
        __insertion_sort(__first, __first + 16, __comp);
        __unguarded_insertion_sort(__first + 16, __last, __comp);
    }
    else
        __insertion_sort(__first, __last, __comp);
}
template <class _RandomAccessIter, class _Tp, class _Compare>
void FABLE_FASTCALL __partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    make_heap(__first, __middle, __comp);
    for (_RandomAccessIter __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, _Tp(*__i), __comp, (ptrdiff_t*)0);
    sort_heap(__first, __middle, __comp);
}
template <class _RandomAccessIter, class _Compare>
inline void FABLE_FASTCALL partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Compare __comp)
{
    __partial_sort(__first, __middle, __last, (typename iterator_traits<_RandomAccessIter>::value_type*)0, __comp);
}
template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void FABLE_FASTCALL __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit, _Compare __comp)
{
    while (__last - __first > 16) {
        if (__depth_limit == 0) {
            partial_sort(__first, __last, __last, __comp);
            return;
        }
        --__depth_limit;
        _RandomAccessIter __cut = __unguarded_partition(__first, __last, _Tp(__median(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)), __comp);
        __introsort_loop(__cut, __last, (_Tp*)0, __depth_limit, __comp);
        __last = __cut;
    }
}
template <class _RandomAccessIter, class _Compare>
void FABLE_FASTCALL sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first != __last) {
        __introsort_loop(__first, __last, (typename iterator_traits<_RandomAccessIter>::value_type*)0, __lg(__last - __first) * 2, __comp);
        __final_insertion_sort(__first, __last, __comp);
    }
}
}
#endif
