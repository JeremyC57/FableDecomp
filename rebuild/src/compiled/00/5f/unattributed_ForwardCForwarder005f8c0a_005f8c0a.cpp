// std::__copy_ptrs(const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last, CDefPointer<const CHeroAbilityDef>* result, const __false_type&) -- STLport 4.6: assigns [first, last) over result element by element
// Leaf: ??$__copy_ptrs@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8C0A, 21 bytes, `ret 8` (__fastcall: first in ecx, last in edx); frame-pointer size TU.
// Name: descriptive, in no PDB. Nothing in Fable.exe calls it: the unit wrote it out for operator= 0x005F9F5A, which expands it in both copy
//   arms (const_pointer sources, STLport 4.6 _vector.c).
// Callee: __copy(first, last, result, const random_access_iterator_tag&, int*) 0x005F847F; the empty tag lives in the high byte of the dead
//   __false_type slot (`lea eax,[ebp+0Bh]`), the null distance pointer is `push 0`.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
extern template CDefPointer<const CHeroAbilityDef>* __fastcall std::__copy(const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const std::random_access_iterator_tag&, int*);   // 0x005F847F, called out of line
#pragma optimize("y", off)
#pragma optimize("s", on)
template CDefPointer<const CHeroAbilityDef>* __fastcall std::__copy_ptrs(const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const std::__false_type&);
