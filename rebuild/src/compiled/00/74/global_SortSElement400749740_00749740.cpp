// SGI sort<SElement4*, Compare>(4-byte elements) -- introsort loop @ 0x007496B0 to depth 2*lg(n), then the final insertion sort (inlined: threshold 16)
// Leaf: ??$sort@PAPBVCThing@@VCCompare_FurthestFromInitPos2D@?A0xc209db61@@@std@@YIXPAPBVCThing@@0VCCompare_FurthestFromInitPos2D@?A0xc209db61@@@Z
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort`: inlined here -- ranges longer than __stl_threshold (16) get `__insertion_sort(first, first + 16, comp)` followed by `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)`, shorter ones a single `__insertion_sort`.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
// propagated; the body is SGI's `sort`. One of 12 bodies of this shape.
// B_SH_FPTARGETSORT (2026-12-22): the predicate is a class of the file's anonymous namespace over const CThing*, as in Ego_r.pdb, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
// std::sort<const CThing**, CCompare_FurthestFromInitPos2D>(first, last, comp) -- order the danger things by distance from the initial position
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00749740, oracle length 112 bytes.
// Retail bytes:  push ebx ; push edi ; mov ebx,edx ; mov edi,ecx ; cmp edi,ebx ; je E ; (n = (last - first) / 4) ; xor ecx,ecx ; cmp eax,1 ; je K ; L: sar eax,1 ; inc ecx ; cmp eax,1 ; jne L ; K: push ebp ; mov ebp,[comp] ; push ebp ; lea eax,[ecx+ecx] ; push eax ; push 0 ; mov edx,ebx ; mov ecx,edi ; call __introsort_loop ; cmp esi,10h ; mov ecx,edi ; push ebp ; jle S ; lea esi,[edi+0x40] ; mov edx,esi ; call __insertion_sort ; push ebp ; push 0 ; mov edx,ebx ; mov ecx,esi ; call __unguarded_insertion_sort_aux ; ... ret 4 ; S: mov edx,ebx ; call __insertion_sort ; ... ret 4
// Shape: STLport 4.6 sort(first, last, comp): __introsort_loop to depth 2 * __lg(n), then __final_insertion_sort expanded in place
//   (threshold 16). /Gr algorithm unit: __fastcall, the comparator by value on the stack.
#include "fable_compiler.h"
class CThing;
namespace {
class CCompare_FurthestFromInitPos2D {                      // Ego_r.pdb, file-local in the CTCStealth unit (empty)
public:
    bool operator()(const CThing* a, const CThing* b) const;   // 0x007483E0
};
}
namespace std {
template <class _Tp> inline _Tp* __value_type(_Tp*) { return (_Tp*)0; }
template <class _Size> inline _Size __lg(_Size __n)
{
    _Size __k;
    for (__k = 0; __n != 1; __n >>= 1)
        ++__k;
    return __k;
}
template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void __fastcall __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit, _Compare __comp);   // 0x007496B0
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);   // 0x00749170
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_insertion_sort_aux(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp);   // 0x00748C10
template <class _RandomAccessIter, class _Compare>
FABLE_FORCEINLINE void __final_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__last - __first > 16) {                       // __stl_threshold
        __insertion_sort(__first, __first + 16, __comp);
        __unguarded_insertion_sort_aux(__first + 16, __last, __value_type(__first), __comp);
    }
    else
        __insertion_sort(__first, __last, __comp);
}
template <class _RandomAccessIter, class _Compare>
void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first != __last) {
        __introsort_loop(__first, __last, __value_type(__first), __lg(__last - __first) * 2, __comp);
        __final_insertion_sort(__first, __last, __comp);
    }
}
template void __fastcall sort(const CThing**, const CThing**, CCompare_FurthestFromInitPos2D);
}
