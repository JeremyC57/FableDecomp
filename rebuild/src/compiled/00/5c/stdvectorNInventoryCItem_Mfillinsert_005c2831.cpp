// std::vector<NInventory::CItem>::_M_fill_insert(iterator position, size_type n, const NInventory::CItem& x) -- STLport fill-insert of n copies of x at position: in place when the spare capacity suffices (shift the tail up, then fill), else through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXPAVCItem@NInventory@@IABV34@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x005C2831, 237 bytes, `ret 0Ch` (thiscall). Callers: vector::insert(pos, n, x) @ 0x005C2A09 (a tail
// `jmp`) and vector::resize(n, x) @ 0x005C2A13 (call 0x005C2A51). Catalog label "STL_VectorInsertRange" is descriptive.
// Callees (all the CItem instantiations of this TU): CItem copy ctor @ 0x005C08E6 (x_copy), __uninitialized_copy(first,
// last, result, const __false_type&) @ 0x005C0DF0, __copy_backward(first, last, result, const random_access_iterator_tag&,
// int*) @ 0x005C135E (this chunk's row), __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x005C0E1B,
// fill(first, last, x) @ 0x005C1121 (CItem::operator= @ 0x005C0C24 per element), ReleaseData @ 0x005C04BF
// (x_copy's only non-trivial member: the implicit CItem destructor inlines to that one call on [ebp-0Ch]),
// _M_insert_overflow(pos, x, const __false_type&, n, false) @ 0x005C276C.
// Body: STLport 4.x _vector.c _M_fill_insert (`_Tp __x_copy = __x;` then the elems_after > n / else arms, each ending in fill).
// Shape: frame-pointer size TU (`idiv` by 0x14, `leave`); elems_after and later `old_finish - n` live in the dead `x` slot
// ([ebp+10h]); every tag temporary sits in the high byte of `position`'s slot ([ebp+0Bh], never written). Same-TU bodies of
// the out-of-line helpers (as in retail's TU) let VC7.1 see that the tag and x_copy references do not escape.
// Layout: a local CItem model -- engine/CItem.h flattens the CCountedPointer member whose out-of-line ReleaseData this body calls.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
namespace std { struct __false_type { __false_type() {} }; }
using std::__false_type;
namespace std { struct random_access_iterator_tag { random_access_iterator_tag() {} }; }
inline void* operator new(unsigned int, void* where) { return where; }
namespace NInventory { class CPerItemData; }
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "engine/CCountedPointer.h"
namespace NInventory {
class CItem {                                              // 0x14 bytes
public:
    long ItemType;                                         // +0x00
    long NumberOfItems;                                    // +0x04
    CCountedPointer<CPerItemData> PPerItemData;            // +0x08
    long AverageBoughtPrice;                               // +0x10
    CItem(const CItem& other);                             // 0x005C08E6
    CItem& operator=(const CItem& other);                  // 0x005C0C24
};
}
using NInventory::CItem;
#pragma auto_inline(off)
namespace std {
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter first, _InputIter last, _ForwardIter result, const __false_type&);
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter first, _Size n, const _Tp& x, const __false_type&);
template <>
CItem* __fastcall __uninitialized_copy<CItem*, CItem*>(CItem* first, CItem* last, CItem* result, const __false_type&)   // 0x005C0DF0
{
    for (; first != last; ++first, ++result)
        new (result) CItem(*first);
    return result;
}
template <>
CItem* __fastcall __uninitialized_fill_n<CItem*, unsigned int, CItem>(CItem* first, unsigned int n, const CItem& x, const __false_type&)   // 0x005C0E1B
{
    for (; n > 0; --n, ++first)
        new (first) CItem(x);
    return first;
}
}
namespace std {
template <class _RandomIter, class _BidiIter, class _Distance>
_BidiIter __fastcall __copy_backward(_RandomIter first, _RandomIter last, _BidiIter result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
}
void __fastcall fill(CItem* first, CItem* last, const CItem& x)   // 0x005C1121
{
    for (; first != last; ++first)
        *first = x;
}
#pragma auto_inline(on)
inline CItem* __copy_backward_ptrs(CItem* first, CItem* last, CItem* result, const __false_type&)
{
    return std::__copy_backward(first, last, result, std::random_access_iterator_tag(), (int*)0);
}
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {   // STLport vector<NInventory::CItem> (12 bytes)
public:
    typedef unsigned int size_type;
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    void _M_fill_insert(T* position, size_type n, const T& x);
protected:
    void _M_insert_overflow(T* position, const T& x, const __false_type&, size_type fill_len, bool atend);   // 0x005C276C
};
template <class T, class A>
void vector<T, A>::_M_fill_insert(T* position, size_type n, const T& x)
{
    if (n != 0) {
        if (size_type(_M_end_of_storage - _M_finish) >= n) {
            CItem x_copy = x;
            const size_type elems_after = _M_finish - position;
            CItem* old_finish = _M_finish;
            if (elems_after > n) {
                std::__uninitialized_copy(_M_finish - n, _M_finish, _M_finish, __false_type());
                _M_finish += n;
                __copy_backward_ptrs(position, old_finish - n, old_finish, __false_type());
                fill(position, position + n, x_copy);
            } else {
                std::__uninitialized_fill_n(_M_finish, n - elems_after, x_copy, __false_type());
                _M_finish += n - elems_after;
                std::__uninitialized_copy(position, old_finish, _M_finish, __false_type());
                _M_finish += elems_after;
                fill(position, old_finish, x_copy);
            }
        } else
            _M_insert_overflow(position, x, __false_type(), n, false);
    }
}
template void vector<NInventory::CItem>::_M_fill_insert(NInventory::CItem*, size_type, const NInventory::CItem&);
}
