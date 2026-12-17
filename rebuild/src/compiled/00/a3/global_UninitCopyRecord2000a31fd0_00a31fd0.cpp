// std::__uninitialized_copy(std::pair<unsigned long, C3DHelperPoint >* first, std::pair<unsigned long, C3DHelperPoint >* last, std::pair<unsigned long, C3DHelperPoint >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@KVC3DHelperPoint@@@std@@PAU12@@std@@YIPAU?$pair@KVC3DHelperPoint@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A31FD0, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00a33d90 (its own std spelling names vector<std::pair<unsigned long, C3DHelperPoint > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<unsigned long, C3DHelperPoint >
//   (K / V from engine/C3DHelperPoint.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?UninitCopy_Record20_00a31fd0@@YIPAUSRecord20_00a31fd0@@PBU1@0PAU1@ABU__false_type@@@Z; its notes (pre-port, local models):
//   _global::UninitCopy_Record20_00a31fd0(const SRecord20_00a31fd0* first, const SRecord20_00a31fd0* last, SRecord20_00a31fd0* result, const __false_type&) -- STLport __uninitialized_copy over 20-byte records: placement copy-construct [first, last), return the advanced result
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31FD0, length 69 bytes (+11 int3 pad), `ret 8`.
//   Callers: 0x00A33DEA / 0x00A33E4B in the vector reallocation 0x00A33D90 (catalog "Vector_Reallocate_C3DAnimationStateAlpha";
//   Ego_r.pdb C3DAnimationStateAlpha is 20 bytes, four unnamed words then AlphaWeight +0x10 -- consistent, unproven).
//   Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated; descriptive
//   record names.
//   Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)`, `__fastcall` (first in ecx, last in
//   edx, result + the tag reference on the stack). A memberwise user copy constructor over a nested 3-word record with
//   its own user copy constructor at +0x04 keeps the second induction pair at &record + 8 (`lea edi,[eax+0Ch]` /
//   `lea esi,[ecx+0Ch]`, GOTCHAS 00776b60 / 00b31a30); the first word goes through ebx directly; placement-new null
//   test on the destination; the advanced result returned in eax.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "rebuild_abi.h"
#include "engine/C3DHelperPoint.h"
#include "stlport/fable_containers.h"

typedef std::pair<unsigned long, C3DHelperPoint > Elem;
template Elem* __fastcall std::__uninitialized_copy<Elem*, Elem*>(Elem*, Elem*, Elem*, const std::__false_type&);
