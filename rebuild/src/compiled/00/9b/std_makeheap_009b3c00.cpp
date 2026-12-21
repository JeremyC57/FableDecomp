// std::__make_heap(iterator first, iterator last, comparator comp, value_type*, int*) -- bottom-up heap construction over the sub-def info map's elements
// Leaf: ??$__make_heap@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@U12@H@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@0V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B3C00, __fastcall (first ecx, last edx; comp, the (T*)0 and the (int*)0 pushed), `ret 0Ch`;
//   calls the out-of-line __adjust_heap 0x009B2F30. Called from __partial_sort 0x009B6AD0 (make_heap's inline front end).
// Identity: the element is pair<unsigned long, CDefClassBase::CSubDefInfo> (the CVectorMap<unsigned long, CSubDefInfo> sub-def map;
//   allocation 0x009B2780 / reserve 0x009B4D80 <- CParentDefClassBase::InternalLoadBinary 0x009AED70). STLport 4.6 _heap.c
//   `__make_heap(first, last, comp, _Tp*, _Distance*)`: the template order <Iter, Compare, _Tp, _Distance>, as every other landed
//   __make_heap row spells it (`...@@U12@H@` / `0PAH`); the former `<.., int, T>(.., int*, T*)` spelling was a local-model order.
//   STLport spelling, in no PDB name set (both PDBs are Dinkumware builds).
// Port (B_SUBDEFSORT_1): the row-local CDefClassBase / pair / CKeyPairCompareLess model and its same-TU __adjust_heap / __push_heap
//   bodies are replaced by stlport/fable_containers.h (FABLE_RETAIL_STLP_HEAP + MAKE_HEAP_BODY: __adjust_heap declared only, out of
//   line at 0x009B2F30) over engine/CVectorMap.h's CKeyPairCompareLess and engine/CDefClassBase.h's CSubDefInfo.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"

typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> Element;
typedef CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> Compare;
template void __fastcall std::__make_heap<Element*, Compare, Element, int>(Element*, Element*, Compare, Element*, int*);
