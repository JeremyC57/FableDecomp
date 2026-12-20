// std::__partial_sort(first, middle, last, value_type*, comp) -- heap-select the smallest (middle - first) elements of the sub-def info map's range into [first, middle), sorted
// Leaf: ??$__partial_sort@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@000V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B6AD0, __fastcall (first ecx, middle edx; last, the (T*)0 and comp pushed), `ret 0Ch`. Callees:
//   __make_heap 0x009B3C00, __adjust_heap 0x009B2F30 (the inline __pop_heap), sort_heap 0x009B5AF0. Called from __introsort_loop
//   0x009B7DD0 (call 0x009B7EB6).
// Identity: the element is pair<unsigned long, CDefClassBase::CSubDefInfo> (allocation 0x009B2780 / reserve 0x009B4D80 <-
//   CParentDefClassBase::InternalLoadBinary 0x009AED70 prove the 8-byte CSubDefInfo and the unsigned CRC key).
// Port (B_SUBDEFSORT_1): the row-local model (local pair, CKeyPairCompareLess and same-TU heap / insertion-sort helper bodies, which
//   called a made-up `__sort_heap`) is replaced by stlport/fable_containers.h's STLport 4.6 _algo.c body (the opt-in set of the landed
//   0x005E2EB0: PARTIAL_SORT_BODY + PARTIAL_SORT_INLINE_MAKE_HEAP + HEAP: make_heap the inline front end over the out-of-line
//   __make_heap, the visible __pop_heap expanded, sort_heap called out of line). It now binds sort_heap 0x009B5AF0 (FableWin.pdb
//   spelling 0x03078D00) and the corrected __make_heap 0x009B3C00.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"

typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> Element;
template void std::__partial_sort(Element*, Element*, Element*, Element*, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo>);
