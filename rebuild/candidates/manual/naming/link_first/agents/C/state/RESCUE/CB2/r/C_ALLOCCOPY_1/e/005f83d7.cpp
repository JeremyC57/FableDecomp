// std::vector<CDefPointer<const CHeroAbilityDef>>::_M_allocate_and_copy(unsigned int n, const T* first, const T* last) -- STLport growth helper: allocate n elements and copy-construct [first, last) into the block, return it
// Leaf: ?_M_allocate_and_copy@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F83D7, 50 bytes, thiscall `ret 0Ch` (`this` unused: the allocator is empty), frame pointer.
// Identity (proven): reloc_bindings names this ?_M_allocate_and_copy@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@...; caller the vector growth 0x005F9F5A.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy(first, last, result, const __false_type&) 0x005F7B30
//   (__fastcall; the empty tag temporary homed in the dead n slot, `lea eax,[ebp+0Bh]`).
// Shape (family K095, representative 0x0045F008): the landed STLport `_M_allocate_and_copy` (0x00AD04E0) in a frame/size TU
//   (`optimize("y", off)` + `("s", on)`) with the copy out of line.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
template CDefPointer<const CHeroAbilityDef>* std::vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy<const CDefPointer<const CHeroAbilityDef>*>(unsigned int, const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*);
