// std::vector<CShoveHaPennyRegionDef>::_M_allocate_and_copy(unsigned int n, const CShoveHaPennyRegionDef* first, const CShoveHaPennyRegionDef* last) -- allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBVCShoveHaPennyRegionDef@@@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@IAEPAVCShoveHaPennyRegionDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAFE8, 71 bytes, thiscall `ret 0Ch`, returns the new block.
// Identity (probable): its caller is the landed vector<CShoveHaPennyRegionDef>::operator= 0x004EAE1E (0x30 stride; _Construct 0x004EAF7E).
// Form: as row 0x004EBEDB (the same template function, other types), shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate expanded in place, as in Fable.exe
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CShoveHaPennyRegionDef.h"

template CShoveHaPennyRegionDef* std::vector<CShoveHaPennyRegionDef>::_M_allocate_and_copy(unsigned int, const CShoveHaPennyRegionDef*, const CShoveHaPennyRegionDef*);
