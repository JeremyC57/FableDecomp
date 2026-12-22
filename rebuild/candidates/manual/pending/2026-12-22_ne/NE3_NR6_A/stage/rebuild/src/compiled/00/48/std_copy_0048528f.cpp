// std::__copy<const CCharString*, CCharString*, int>(first, last, result, random_access_iterator_tag, int*) -- element assignment over a counted range
// Leaf: ??$__copy@PBVCCharString@@PAV1@H@std@@YIPAVCCharString@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048528F; size-optimised TU, no frame pointer.
// Name: STLport 4.6 __copy, random-access form; the element is the class whose operator= 0x0099EFB0 it calls. Retail holds two equal bodies of it
//   (const and non-const source); which one is the const-source instance is the best guess of the research (descriptive).
#include "fable_compiler.h"
#pragma optimize("s", on)

class CCharString {
public:
    void* PStringData;                                     // +0x00
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

namespace std {
struct random_access_iterator_tag { };

template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                                  const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template CCharString* __fastcall __copy<const CCharString*, CCharString*, int>(const CCharString*, const CCharString*, CCharString*, const random_access_iterator_tag&, int*);
}
