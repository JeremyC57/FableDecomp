// std::vector<unsigned long>::_M_allocate_and_copy<const unsigned long*>(unsigned int n, const unsigned long* first, const unsigned long* last) -- malloc n words (none for zero), copy [first, last) into them, return the new block
// Leaf: ??$_M_allocate_and_copy@PBK@?$vector@KV?$allocator@K@std@@@std@@IAEPAKIPBK0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045BCF2, `ret 0Ch`; thiscall (this is not used); size TU with frame pointer, the tag temporary is homed in the high byte of n's slot.
// Name: the STLport 4.6 form of this body; vector<unsigned long>::operator= 0x0045BC09 calls it under this name.
// Callees: malloc 0x00BFEA0E, std::__uninitialized_copy<const unsigned long*, unsigned long*>(..., const __true_type&) 0x0045BCC1 (__fastcall).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_TRUE_UNINIT_COPY_FASTCALL_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
template unsigned long* std::vector<unsigned long>::_M_allocate_and_copy<const unsigned long*>(unsigned int, const unsigned long*, const unsigned long*);
