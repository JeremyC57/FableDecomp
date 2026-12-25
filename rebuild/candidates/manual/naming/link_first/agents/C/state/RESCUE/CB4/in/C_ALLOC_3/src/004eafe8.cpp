// std::vector<CShoveHaPennyRegionDef>::_M_allocate_and_copy<const CShoveHaPennyRegionDef*>(size_t, const CShoveHaPennyRegionDef*, const CShoveHaPennyRegionDef*) -- STLport 4.6 _vector.h
// Leaf: ??$_M_allocate_and_copy@PBVCShoveHaPennyRegionDef@@@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@IAEPAVCShoveHaPennyRegionDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAFE8, 71 bytes, `ret 0Ch`; size TU. Called by vector<CShoveHaPennyRegionDef>::operator= 0x004EAE1E.
// Callees: malloc 0x00BFEA0E and _Construct 0x004EAF7E per element. The member template with an iterator argument, as the landed 0x0046F020.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)
template CShoveHaPennyRegionDef* std::vector<CShoveHaPennyRegionDef>::_M_allocate_and_copy(unsigned int, const CShoveHaPennyRegionDef*, const CShoveHaPennyRegionDef*);
