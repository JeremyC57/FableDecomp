// std::vector::erase(iterator first, iterator last) -- (vector<CFadeInFadeOutBase>) STLport range erase: assign the tail [last, finish) down onto first with the out-of-line __copy, destroy the vacated (trivially destructible) tail, finish = the new end; returns first
// Leaf: ?erase@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@QAEPAVCFadeInFadeOutBase@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059485B, 37 bytes, thiscall `ret 8`; frame-pointer size-optimised TU (`push ebp ; mov ebp,esp`, the empty random_access_iterator_tag homed in the dead argument slot `[ebp+0Bh]`).
// Identity (proven): vector<CFadeInFadeOutBase>::erase; evidence: its only caller is the resize 0x00594CEE (`imul esi,esi,1Ch`), reached through 0x00594DF4 from the CTCInventory constructor 0x00590D32 -- Ego_r.pdb CTCInventory::ContextSensitiveFadeTimes, vector<CFadeInFadeOutBase> (28 bytes). The catalog's CDegradableInfo (also 28 bytes, a def's vector) is a propagated label.
// Label: the manifest's "Vector_InsertRange_CDegradableInfo" is descriptive / propagated (family H062: six range erases whose element assignment is not trivial to STLport, one per element).
// Callee: std::__copy<CFadeInFadeOutBase*, CFadeInFadeOutBase*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x005926CE (__fastcall, the counted assignment loop).
// Shape: STLport 4.6 `erase(first, last) { pointer i = __copy_ptrs(last, _M_finish, first, _TrivialAss()); _Destroy(i, _M_finish); _M_finish = i;
//   return first; }` -- `__copy_ptrs(..., __false_type)` inline forwarding to the out-of-line `__copy`, the trivial destructor loop empty.
// The out-of-line __copy COMDAT (0x005926CE) has its body in stlport/fable_containers.h (the tag never touched): VC7.1 then homes the
// empty tag temporary over first's argument slot as retail does (GOTCHAS 2026-10-20: COMDAT template instantiations deserve bodies).
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CFadeInFadeOutBase.h"
template CFadeInFadeOutBase* std::vector<CFadeInFadeOutBase>::erase(CFadeInFadeOutBase*, CFadeInFadeOutBase*);
