// std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::_M_allocate_and_copy<const pair*>(size_type n, first, last) -- STLport growth helper: allocate n elements and copy-construct [first, last) into the block, return it
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@2@@std@@IAEPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@1@IPBU21@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9A3C, 50 bytes, thiscall `ret 0Ch` (`this` unused: the allocator is empty), frame pointer.
//   Caller: vector<pair<long, CDefPointer<const CHeroAbilityDef> > >::operator= 0x005FA1BA (grow arm).
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy(first, last, result, const __false_type&) 0x005F9132
//   (__fastcall, out of line: FABLE_STLP_OUTOFLINE_UNINIT_COPY; the empty tag temporary homed in the dead n slot, `lea eax,[ebp+0Bh]`).
// Port (agent DEF41, 2026-12-07; with 0x005FA1BA): the landed 0x009F65E0 recipe (FABLE_RETAIL_STLP_VECTOR_C +
//   FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22: STLport 4.6 _vector.h's protected member template, defined in class).
//   The self was ?_M_allocate_and_copy@?$vector@...@IAEPAU...@IPBU32@0@Z, a non-template member; STLport 4.6 declares it a member template
//   (_STLP_MEMBER_TEMPLATES, VC7.1), as the landed selves of 0x005C144A / 0x009F65E0 spell it. No `#pragma optimize("y", off)`: the
//   frame comes in size mode without it.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;

template std::pair<long, CDefPointer<const CHeroAbilityDef> >* std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::_M_allocate_and_copy<const std::pair<long, CDefPointer<const CHeroAbilityDef> >*>(unsigned int, const std::pair<long, CDefPointer<const CHeroAbilityDef> >*, const std::pair<long, CDefPointer<const CHeroAbilityDef> >*);
