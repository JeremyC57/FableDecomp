// std::__copy_ptrs(const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last, CDefPointer<const CHeroAbilityDef>* result, const std::__false_type&)
// Leaf: ??$__copy_ptrs@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8C0A, 21 bytes, `ret 8` (/Gr: first in ecx and last in edx go through untouched).
// Callee: std::__copy<const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, int> 0x005F847F.
// Shape: STLport `return __copy(first, last, result, random_access_iterator_tag(), (int*)0);`: the empty iterator tag is homed in the high
//   byte of the dead __false_type argument, frame-pointer size TU.
// No call or pointer to this address is in Fable.exe: vector::operator= 0x005F9F5A has the body inline.
#pragma optimize("s", on)
#pragma optimize("y", off)
class CHeroAbilityDef;
template <class T> class CDefPointer;               // pointers only: engine/CDefPointer.h brings the body of __copy into this file

namespace std {
struct __false_type { };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*);   // 0x005F847F

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
typedef CDefPointer<const CHeroAbilityDef> TAbilityDefPointer;
template TAbilityDefPointer* __fastcall __copy_ptrs(const TAbilityDefPointer* __first, const TAbilityDefPointer* __last, TAbilityDefPointer* __result, const __false_type&);
}
