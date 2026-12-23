// std::vector::erase(iterator first, iterator last) -- (vector<NInventory::CItem >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy the vacated tail through the out-of-line __destroy_aux, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEPAVCItem@NInventory@@PAV34@0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1ECC, 55 bytes (size-optimised TU, frame pointer, odd entry), thiscall, `ret 8`, returns first.
// Identity: std::vector<NInventory::CItem >::erase(iterator, iterator) -- proven; evidence: its callers are CTCInventoryBase::ReturnAllConfiscatedItems 0x005BF91A and OnSerialise 0x005BFD5E, which erase [begin, end) of the vector at +0xAC = Ego_r.pdb CTCInventoryBase::ConfiscatedItems (+0xBC less four 4-byte vector shrinks; vector<NInventory::CItem>), the clear() 0x005C2761 and resize 0x005C2A13; the 0x14-byte element's operator= 0x005C0C24 copies ItemType / NumberOfItems, assigns the CCountedPointer PPerItemData at +8 (0x005C077F) and copies AverageBoughtPrice (+0x10), and the destroy loop calls CItem's scalar deleting destructor 0x005C1390 (the PDB names a non-virtual ??_GCItem); the PDB name sets hold vector<NInventory::CItem>::erase
//   Family G072 (seven byte-identical bodies, one COMDAT per T: retail has no ICF). Catalogue label "std::vector_assign_from_range" is propagated/behavioural.
// Callees: std::__copy<T*, T*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x005C12FA (`__fastcall`: first in
//   ecx, last in edx, result / tag reference / null distance pointer on the stack, `ret 0Ch`; 0x14-byte elements, the element's
//   operator= 0x005C0C24); std::__destroy_aux<T*>(first, last, const __false_type&) 0x005C18C6 (`__fastcall`, `ret 4`; CItem's scalar deleting destructor 0x005C1390 called with 0 per element).
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` -- the family G067 body with __copy left out of line: both callees are same-TU noinline
//   `__fastcall` bodies that never touch their tag, so VC7.1 homes both tags in the live `first` slot ([ebp+0Bh]) as retail does.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF
#include "fable_compiler.h"
// Mode and copies (NF416, T3 nf409 R-NF409-1 b): there is no `#pragma optimize("y", off)`. No CompilerFlags. The erase leaf is
//   framed without it too: its section is byte-equal with and without the pragma. The pragma framed only the end-of-TU template
//   instances and the compiler-generated members. Three changes, each measured with the others in place:
//   - no y-off;
//   - an implicit ~CItem;
//   - a __fastcall _Destroy(T*), the /Gr convention of the row's other free templates.
//   With all three, every copy the change touches is EQ at its table address: __copy 0x005C12FA (leaf-referenced; at HEAD a
//   51-byte framed NEQ), __destroy_aux 0x005C18C6, ??_GCItem 0x005C1390, ~CCountedPointer / ??4 / ShareData 0x005C04BF /
//   0x005C077F / 0x005C04EB, and CItem::operator= 0x005C0C24. The unreferenced 8-byte _Destroy(CItem*) copy has one retail home
//   whose call resolves to 0x005C1390: 0x005C149E. ReleaseData's NEQ at 005c04bf is unchanged from HEAD.
//   Leaving one change out:
//   - y-off kept: ??_G is framed, 34 bytes;
//   - ~CItem kept: __destroy_aux is 27 v 29 bytes and ??_G calls ??1CItem;
//   - cdecl _Destroy: a 12-byte copy with no retail home.
#pragma optimize("s", on)
#include <stddef.h>
#include "engine/CCountedPointer.h"
namespace NInventory {
class CPerItemData;
class CItem {                                                // 0x14 bytes (Ego_r.pdb)
public:
    long                          ItemType;                  // +0x00
    long                          NumberOfItems;             // +0x04
    CCountedPointer<CPerItemData> PPerItemData;              // +0x08
    long                          AverageBoughtPrice;        // +0x10
    CItem& operator=(const CItem& other);                    // 0x005C0C24, declared: its strong home is the only definition
    // ~CItem implicit (NF416): retail's ??_GCItem 0x005C1390 calls ~CCountedPointer<CPerItemData> 0x005C04BF on +8 directly
};
}

namespace std {

struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _Tp> class allocator { public: allocator() { } };

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _Tp, class _Alloc>
class _Vector_base {
public:
    _Tp* _M_start;                                              // +0x00
    _Tp* _M_finish;                                             // +0x04
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;     // +0x08
};

#pragma auto_inline(off)
template <class _RandomAccessIter, class _OutputIter, class _Distance>                   // 0x005C12FA (same-TU body)
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                                                  const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
#pragma auto_inline(on)

template <class _Tp>
FABLE_FORCEINLINE _Tp* __copy_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);
}

template <class _Tp> inline void __fastcall _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }   // retail copy 0x005C149E (unreferenced)

#pragma auto_inline(off)
template <class _ForwardIterator>                                                        // 0x005C18C6 (same-TU body)
__declspec(noinline) void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}
#pragma auto_inline(on)

template <class _Tp> FABLE_FORCEINLINE void _Destroy(_Tp* __first, _Tp* __last) { __destroy_aux(__first, __last, __false_type()); }

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* pointer;
    typedef _Tp* iterator;
    typedef __false_type _TrivialAss;
    iterator erase(iterator __first, iterator __last)
    {
        pointer __i = __copy_ptrs(__last, this->_M_finish, __first, _TrivialAss());
        _Destroy(__i, this->_M_finish);
        this->_M_finish = __i;
        return __first;
    }
};

typedef NInventory::CItem _Elem;
template vector<_Elem>::iterator vector<_Elem>::erase(vector<_Elem>::iterator, vector<_Elem>::iterator);

} // namespace std