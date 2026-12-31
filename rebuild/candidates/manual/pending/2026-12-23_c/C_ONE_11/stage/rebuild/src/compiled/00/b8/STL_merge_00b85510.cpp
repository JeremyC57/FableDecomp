// std::merge(CSortElement* first1, CSortElement* last1, CSortElement* first2, CSortElement* last2, CSortElement* result, CSortLess comp) -- SGI merge of two sorted runs of CEngineSubPrimitiveRenderer::CSortElement by the unsigned sort value (the second run's element goes first only when strictly smaller), then both tails copied with the counted copy loop
// Leaf: ??$merge@PAVCSortElement@CEngineSubPrimitiveRenderer@@PAV12@PAV12@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@YIPAVCSortElement@CEngineSubPrimitiveRenderer@@PAV12@0000U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B85510, 127 bytes, `ret 10h` (__fastcall: first1 in ecx, last1 in edx,
// first2, last2, result and the 4-byte comparator slot on the stack -- the SGI/STLport algorithm TUs are /Gr). No callees.
// Element: Ego_r.pdb CEngineSubPrimitiveRenderer::CSortElement (8 bytes) { ulong SortValue; CEngineSubPrimitiveBase*
// SubPrimitive; }; the comparator orders by SortValue unsigned (`cmp ebx,[ecx] ; jae`). Same element and comparator as
// the matched insertion sort 0x00B85B30 (chunk 356) beside it.
// Shape: `while (first1 != last1 && first2 != last2) { if (comp(*first2, *first1)) *result = *first2++; else *result =
// *first1++; ++result; } return copy(first2, last2, copy(first1, last1, result));` -- copy() of a non-trivial-traits
// element is STLport's `__copy(first, last, result, random_access_iterator_tag, Distance*)` counted loop, both inlined
// (VC7.1 folds source and destination into one `[ecx+eax]` walk). The SubPrimitive word is copied through ebx after
// the branch join.
// Label: catalogued as Dinkumware `_Merge<CSortElement*, CSortElement*, CSortElement*>`.
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RADIXSORT
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SORTELEMENT_LESS_ONE
#include "engine/CEngineSubPrimitiveRenderer.h"
#include "stlport/fable_containers.h"

typedef CEngineSubPrimitiveRenderer::CSortElement CSortElement;

// STLport 4.6 _algo.h merge with a comparison
namespace std {
template <class _InputIter1, class _InputIter2, class _OutputIter, class _Compare>
_OutputIter FABLE_FASTCALL merge(_InputIter1 __first1, _InputIter1 __last1, _InputIter2 __first2, _InputIter2 __last2,
                                 _OutputIter __result, _Compare __comp)
{
    while (__first1 != __last1 && __first2 != __last2) {
        if (__comp(*__first2, *__first1)) {
            *__result = *__first2;
            ++__first2;
        }
        else {
            *__result = *__first1;
            ++__first1;
        }
        ++__result;
    }
    return __copy_ptrs(__first2, __last2, __copy_ptrs(__first1, __last1, __result, __false_type()), __false_type());
}

template CSortElement* FABLE_FASTCALL merge<CSortElement*, CSortElement*, CSortElement*, less<CSortElement> >(CSortElement*, CSortElement*,
    CSortElement*, CSortElement*, CSortElement*, less<CSortElement>);
}
