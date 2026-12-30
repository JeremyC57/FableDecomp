// std::vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy(unsigned int n, const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last) -- STLport 4.6 growth helper: allocate n elements, copy-construct [first, last) into the block and return it
// Leaf: ??$_M_allocate_and_copy@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F83D7, 50 bytes, thiscall `ret 0Ch` (`this` is not read: the allocator is empty), frame pointer, size TU.
// Name: a member template of STLport 4.6 _vector.h, in no PDB; its only caller is operator= 0x005F9F5A, which passes const_pointer sources.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy(first, last, result, const __false_type&) 0x005F7B30 (__fastcall; the
//   empty tag lives in the dead n slot, `lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
extern template CDefPointer<const CHeroAbilityDef>* __fastcall std::__uninitialized_copy(const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const std::__false_type&);   // 0x005F7B30, called out of line
#pragma optimize("y", off)
#pragma optimize("s", on)
template CDefPointer<const CHeroAbilityDef>* std::vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy(size_type, const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*);
