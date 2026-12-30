// SGI sort<SElement8*, Compare>(8-byte elements) -- introsort loop @ 0x005E37D0 to depth 2*lg(n), then the final insertion sort (inlined: threshold 16)
// Leaf: ??$sort@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@0V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3AD0, oracle length 115 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push edi ; mov ebx,edx ; mov edi,ecx ; cmp edi,ebx ; je E ; (n = (last - first) / 8) ; xor ecx,ecx ; cmp eax,1 ; je K ; L: sar eax,1 ; inc ecx ; cmp eax,1 ; jne L ; K: push ebp ; mov ebp,[comp] ; push ebp ; lea eax,[ecx+ecx] ; push eax ; push 0 ; mov edx,ebx ; mov ecx,edi ; call __introsort_loop ; cmp esi,10h ; mov ecx,edi ; push ebp ; jle S ; lea esi,[edi+0x80] ; mov edx,esi ; call __insertion_sort ; push ebp ; push 0 ; mov edx,ebx ; mov ecx,esi ; call __unguarded_insertion_sort_aux ; ... ret 4 ; S: mov edx,ebx ; call __insertion_sort ; ... ret 4
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort`: inlined here -- ranges longer than __stl_threshold (16) get `__insertion_sort(first, first + 16, comp)` followed by `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)`, shorter ones a single `__insertion_sort`.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
// propagated; the body is SGI's `sort`. One of 22 bodies of this shape.
#include "engine/EAnimComponent.h"
class CAnimComponentBase; template <class T> class CIVCountedPointer;
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Size, class _Cmp> void __fastcall __introsort_loop(_It, _It, _Tp*, _Size, _Cmp);
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
template <class _It, class _Tp, class _Cmp> void __fastcall __unguarded_insertion_sort_aux(_It, _It, _Tp*, _Cmp);
template <class _It, class _Cmp> void __fastcall sort(_It, _It, _Cmp);
}
#include "fable_compiler.h"
namespace std { template <> struct pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > {
    unsigned char _body[0x8];
}; }
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > SElement8;

template <> class CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > { public:                        // 4-byte comparison functor passed by value
    void* m_context;
};
typedef CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > SCompare;

template<class Size> inline Size Lg(Size n)
{
    Size k;
    for (k = 0; n != 1; n >>= 1)
        ++k;
    return k;
}

FABLE_FORCEINLINE void FinalInsertionSort(SElement8* first, SElement8* last, SCompare comp)
{
    if (last - first > 16) {
        std::__insertion_sort(first, first + 16, comp);
        std::__unguarded_insertion_sort_aux(first + 16, last, (SElement8*)0, comp);
    }
    else
        std::__insertion_sort(first, last, comp);
}
namespace std {
template <> void __fastcall sort(SElement8* first, SElement8* last, SCompare comp)
{
    if (first != last) {
        std::__introsort_loop(first, last, (SElement8*)0, Lg(last - first) * 2, comp);
        FinalInsertionSort(first, last, comp);
    }
}
}