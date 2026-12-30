// std::vector<CDefPointer<const CHeroAbilityDef> >::operator=(const vector& x) -- STLport 4.6 vector assignment of def pointers: reallocate when x outgrows the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail; returns *this
// Leaf: ??4?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9F5A, 177 bytes, `ret 4`; caller CTCInventoryAbilities::GetPrioritisedAbilityDefs 0x005F4C31.
// Callees: _M_allocate_and_copy<const CDefPointer<..>*> 0x005F83D7, _M_clear 0x005F9F37, __copy(first, last, result, const
//   random_access_iterator_tag&, int*) 0x005F847F (through the expanded __copy_ptrs), __destroy_aux(first, last, const __false_type&) 0x005F939F
//   (through the expanded _Destroy), __uninitialized_copy(first, last, result, const __false_type&) 0x005F7B30.
// Shape: the shared header's _vector.c operator=, as the pair vector's 0x005FA1BA of the same unit; frame-pointer size TU; x stays in ebx and its
//   slot holds x._M_finish, the empty tags live in the high byte of that slot, __copy's null distance pointer is pushed once above the size test.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
extern template CDefPointer<const CHeroAbilityDef>* __fastcall std::__uninitialized_copy(const CDefPointer<const CHeroAbilityDef>*, const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const std::__false_type&);   // 0x005F7B30, called out of line
#pragma optimize("s", on)
template std::vector<CDefPointer<const CHeroAbilityDef> >& std::vector<CDefPointer<const CHeroAbilityDef> >::operator=(const std::vector<CDefPointer<const CHeroAbilityDef> >&);
