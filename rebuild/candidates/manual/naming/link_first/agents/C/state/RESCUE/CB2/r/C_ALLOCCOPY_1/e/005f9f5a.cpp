// std::vector<CDefPointer<const CHeroAbilityDef> >::operator=(const vector& x) -- STLport vector assignment of def pointers: reallocate when x outgrows the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail; returns *this
// Leaf: ??4?$vector@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9F5A, 177 bytes, `ret 4`; caller CTCInventoryAbilities::
//   GetPrioritisedAbilityDefs 0x005F4C31 (the result vector assigned from the prioritised local).
// Callees: _M_allocate_and_copy(n, first, last) 0x005F83D7, _M_clear() 0x005F9F37 (landed), `__copy(first, last, result,
//   const random_access_iterator_tag&, int*)` 0x005F847F (this chunk; reached through the inline `__copy_ptrs(..,
//   __false_type)`), `__destroy_aux(first, last, const __false_type&)` 0x005F939F (landed; through the inline
//   `_Destroy(first, last)`), `__uninitialized_copy(first, last, result, const __false_type&)` 0x005F7B30.
// Label correction: the catalog `std_vector_resize_grow` is behavioural; the body is STLport 4.x `vector::operator=`
//   verbatim (the landed vector<CRGBColour> 0x0045BAAA template, here with the element copy out of line).
// Shape: frame pointer kept in a size TU (`#pragma optimize("y", off)` + `("s", on)`); x stays in ebx and its slot holds
//   x._M_finish; the empty tags are homed in the high byte of that slot (`lea [ebp+0Bh]`); the `push 0` Distance* shared
//   by both copy arms is hoisted above the size test.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
template std::vector<CDefPointer<const CHeroAbilityDef> >& std::vector<CDefPointer<const CHeroAbilityDef> >::operator=(const std::vector<CDefPointer<const CHeroAbilityDef> >&);
