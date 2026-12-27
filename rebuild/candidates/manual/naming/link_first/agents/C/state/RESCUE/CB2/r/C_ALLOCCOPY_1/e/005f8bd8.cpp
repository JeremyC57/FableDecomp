// std::vector<std::pair<long, EHeroAbility>>::_M_allocate_and_copy(unsigned int n, const T* first, const T* last) -- STLport growth helper: allocate n elements and copy-construct [first, last) into the block, return it
// Leaf: ?_M_allocate_and_copy@?$vector@U?$pair@JW4EHeroAbility@@@std@@
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8BD8, 50 bytes, thiscall `ret 0Ch` (`this` unused: the allocator is empty), frame pointer.
// Identity (proven): reloc_bindings names this ?_M_allocate_and_copy@?$vector@U?$pair@JW4EHeroAbility@@@std@@...; caller vector::operator= 0x005F9074.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy(first, last, result, const __false_type&) 0x005F8325
//   (__fastcall; the empty tag temporary homed in the dead n slot, `lea eax,[ebp+0Bh]`).
// Shape (family K095, representative 0x0045F008): the landed STLport `_M_allocate_and_copy` (0x00AD04E0) in a frame/size TU
//   (`optimize("y", off)` + `("s", on)`) with the copy out of line.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template std::pair<long, EHeroAbility>* std::vector<std::pair<long, EHeroAbility> >::_M_allocate_and_copy<const std::pair<long, EHeroAbility>*>(unsigned int, const std::pair<long, EHeroAbility>*, const std::pair<long, EHeroAbility>*);
