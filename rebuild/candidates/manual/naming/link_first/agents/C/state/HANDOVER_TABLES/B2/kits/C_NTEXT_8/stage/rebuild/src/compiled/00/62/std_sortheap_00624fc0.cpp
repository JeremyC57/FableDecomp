// std::sort_heap(CTestQuest* first, CTestQuest* last, CTestQuestNameCompare comp) -- SGI sort_heap over the test-quest list: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAVCTestQuest@@VCTestQuestNameCompare@@@std@@YIXPAVCTestQuest@@0VCTestQuestNameCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00624FC0, length 199 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the
// byte-identical skeleton; the only non-string callee is the landed SGI `__pop_heap<CTestQuest*, ...,
// CTestQuestNameCompare>` @ 0x00624800 (one of its four front-end callers is 0x00625054, inside this body),
// and the stride is 0x1C (the 0x92492493 reciprocal + `add edx,ecx ; sar edx,4` divide by 28).
// Callees: __pop_heap @ 0x00624800, CCharString::CCharString(const CCharString&) @ 0x0099EC30 (x6).
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline. The value copy `CTestQuest(*(last - 1))` is CTestQuest's IMPLICIT copy constructor,
// inlined here (the __pop_heap TU calls an out-of-line copy at 0x004A89D0): six CCharString copy constructors
// in member order with the ColourIndex dword moved between HSPName and DisplayName. Layout from the landed
// CTestQuest sources (PDB member names).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#include "engine/CTestQuest.h"

namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIter __first, _RandomAccessIter __last, _RandomAccessIter __result, _Tp __value, _Compare __comp, _Distance*);   // 0x00624800

template <class _RandomAccessIter, class _Tp, class _Compare>
inline void __pop_heap_aux(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    __pop_heap(__first, __last - 1, __last - 1, _Tp(*(__last - 1)), __comp, (int*)0);
}
template <class _RandomAccessIter, class _Compare>
inline void pop_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    __pop_heap_aux(__first, __last, __first, __comp);   // the third argument only names the value type
}
template <class _RandomAccessIter, class _Compare>
void __fastcall sort_heap(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    while (__last - __first > 1)
        pop_heap(__first, __last--, __comp);
}
template void __fastcall sort_heap(CTestQuest*, CTestQuest*, CTestQuestNameCompare);
}
