// Leaf: ??$__copy@PBVCVertexGroupBlock@@PAV1@H@std@@YIPAVCVertexGroupBlock@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// std::__copy(const CVertexGroupBlock* first, const CVertexGroupBlock* last, CVertexGroupBlock* result, const random_access_iterator_tag&, int*) -- STLport __copy<const CVertexGroupBlock*>: counted forward assignment of 24-byte elements, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADC120, length 79 bytes, `ret 0Ch`.
// Callees: std::vector<unsigned long>::operator= @ 0x0045BC09; CRetailTree_0045c811::operator= @ 0x0045C79E (m_tree).
// Shape: STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the signed element
// count `last - first` is computed once (imul 0x2aaaaaab ; sar 2 (/24)), then the element's implicit operator= inlined memberwise (each member with its own assignment is a `push src ; mov ecx,dst ; call`, a plain word a direct move),
// both pointers stepped by 0x18; the advanced result is returned (the untouched result for an empty range).
// /Gr algorithm TU: __fastcall, first in ecx, last in edx, result + the tag reference + the null distance pointer on
// the stack (callers push `0`, `lea` of a dead slot, result).
// Label correction: the catalog's `_Copy_impl<std::pair<CCharString,CCharString>*,...>` is propagated; same element shape as 0x00ADC0D0 (a second instantiation in the same TU: identical body, separate COMDAT).
// NF70 (round 7, land1117fu): the stand-in tree struct(s) CRetailTree_0045c811 are now the STLport std::map<unsigned long, long> from stlport/fable_map.h; the implicit map/set operator= is inline and calls the instance's out-of-line _Rb_tree::operator=.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "engine/CVertexGroupBlock.h"
template CVertexGroupBlock* __fastcall std::__copy<const CVertexGroupBlock*, CVertexGroupBlock*, int>(const CVertexGroupBlock*, const CVertexGroupBlock*, CVertexGroupBlock*, const std::random_access_iterator_tag&, int*);
