// std::__final_insertion_sort(first, last, comp) -- (pair<long, CCountedPointer<CRegionConnectionNode> > elements, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> >) STLport sort tail: insertion-sort the first 16 elements and run the unguarded insertion over the rest, or insertion-sort a short range whole
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008296F0, 80 bytes (+ int3 padding), __fastcall (first ecx, last edx), `ret 4` (the 4-byte
//   comparator); speed TU (`imul` reciprocal 0x2AAAAAAB for the 12-byte count, threshold `lea edi,[ecx+0C0h]`).
// Identity (proven): __final_insertion_sort<pair<long, CCountedPointer<CRegionConnectionNode> >*, CKeyPairCompareLess<..> >; evidence: its
//   only caller is the sort 0x008298F0 (0x00829937) of CRegionConnectionGraph::GraphNodes; its callees are that element's landed
//   __insertion_sort 0x008295E0 and __unguarded_insertion_sort_aux 0x00828D80 (both __fastcall, out of line); 12-byte stride (threshold 0xC0).
// Naming (NFB12 sort829, account B's acctB_b12b13 line 3): was the free stand-in FinalInsertionSort_SElement12_008296f0 over 12-byte SElement12
//   blobs (propagated `make_heap` label); now the STLport instance on the shared headers: stlport/fable_containers.h FABLE_RETAIL_STLP_SORT_FASTCALL_BODY (the
//   out-of-line __insertion_sort / __unguarded_insertion_sort_aux declarations and the inline `__unguarded_insertion_sort` passing
//   `_STLP_VALUE_TYPE` = `(_Tp*)0`, `push 0`) with the NF180 nested FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE declaration, defined
//   here in the STLport 4.6 _algo.c text (the landed NF180 0x00CB70E0 body), so both callee relocations bind the self rows' spellings. Descriptive-by-library (STLport instances are in neither PDB).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CRegionConnectionNode;
namespace std {
template<class _RandomAccessIter,class _Compare>
void __fastcall __final_insertion_sort(_RandomAccessIter __first,_RandomAccessIter __last,_Compare __comp) {
    if(__last-__first>__stl_threshold) {
        __insertion_sort(__first,__first+__stl_threshold,__comp);
        __unguarded_insertion_sort(__first+__stl_threshold,__last,__comp);
    } else
        __insertion_sort(__first,__last,__comp);
}
template void __fastcall __final_insertion_sort(pair<long, CCountedPointer<CRegionConnectionNode> >*, pair<long, CCountedPointer<CRegionConnectionNode> >*, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> >);
}
