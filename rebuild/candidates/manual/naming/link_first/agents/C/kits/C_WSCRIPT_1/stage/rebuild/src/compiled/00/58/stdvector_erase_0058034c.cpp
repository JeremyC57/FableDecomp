// std::vector::erase(iterator first, iterator last) -- (vector<CHeroMarriageInfo>) STLport range erase: assign the tail [last, finish) down onto first with the out-of-line __copy, destroy the vacated (trivially destructible) tail, finish = the new end; returns first
// Leaf: ?erase@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEPAVCHeroMarriageInfo@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0058034C, 37 bytes, thiscall `ret 8`; frame-pointer size-optimised TU (`push ebp ; mov ebp,esp`, the empty random_access_iterator_tag homed in the dead argument slot `[ebp+0Bh]`).
// Identity (probable): vector<CHeroMarriageInfo>::erase; evidence: its callers (the reallocate 0x005806DF, the resize 0x005811F1 with a 24-byte stride, the vector transfer 0x0058165D) are reached from CTCHeroStats::OnSerialise 0x0057E2F1; the 24-byte element is CHeroMarriageInfo (Ego_r.pdb {WifeUID, MaritalHomeUID, State, GayMarriage}; Ego_r has GFSerialiseVectorBinaryIn<CHeroMarriageInfo> and back_insert_iterator<vector<CHeroMarriageInfo> >). Probable: Ego_r's CTCHeroStats::Marriages is still a list, so the vector member is not in the PDB layout.
// Label: the manifest's "Vector_CopyAssign" is descriptive / propagated (family H062: six range erases whose element assignment is not trivial to STLport, one per element).
// Callee: std::__copy<CHeroMarriageInfo*, CHeroMarriageInfo*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x0057F29E (__fastcall, the counted assignment loop).
// Shape: STLport 4.6 `erase(first, last) { pointer i = __copy_ptrs(last, _M_finish, first, _TrivialAss()); _Destroy(i, _M_finish); _M_finish = i;
//   return first; }` -- `__copy_ptrs(..., __false_type)` inline forwarding to the out-of-line `__copy`, the trivial destructor loop empty.
// stlport/fable_containers.h, instantiated here: this file sees the body of the out-of-line __copy (0x0057F29E), so VC7.1 homes the
// empty tag temporary over first's argument slot as retail does (GOTCHAS 2026-10-20: COMDAT template instantiations deserve bodies).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template CHeroMarriageInfo* std::vector<CHeroMarriageInfo >::erase(CHeroMarriageInfo* __first, CHeroMarriageInfo* __last);
