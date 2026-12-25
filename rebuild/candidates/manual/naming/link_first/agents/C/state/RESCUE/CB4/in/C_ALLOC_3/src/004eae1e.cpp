// std::vector<CShoveHaPennyRegionDef>::operator=(const vector&) -- STLport 4.6 _vector.c
// Leaf: ??4?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAE1E, 242 bytes; size TU. The pointer differences divide by 48, the size of CShoveHaPennyRegionDef (Ego_r.pdb, shared header).
// Callees: _M_allocate_and_copy 0x004EAFE8, _M_clear 0x004EAF10, __copy_ptrs 0x004EAF33, __destroy_aux 0x004DA5FE, _Construct 0x004EAF7E (it stores the class table 0x0124383C).
// Shape: __destroy_aux keeps its body visible: retail does not write its tag byte again, VC7.1 drops that store only when it sees that the body never
//   reads the tag. The other callees are declarations.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)
template std::vector<CShoveHaPennyRegionDef>& std::vector<CShoveHaPennyRegionDef>::operator=(const std::vector<CShoveHaPennyRegionDef>&);
