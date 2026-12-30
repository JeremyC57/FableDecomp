// std::__copy_backward_ptrs<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy_backward with the random-access tag
// Leaf: ??$__copy_backward_ptrs@PAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@@std@@YIPAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005790E7, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy_backward<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, int> 0x00578CF7 (landed).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#include "engine/CTCInventoryExperience.h"
#include "stlport/fable_containers.h"   // __false_type, random_access_iterator_tag
#pragma optimize("s", on)
namespace std {
template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*);   // 0x00578CF7
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_backward_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template CTCInventoryExperience::ExperienceSpendInfo* __fastcall __copy_backward_ptrs<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*>(CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, const __false_type&);
}
