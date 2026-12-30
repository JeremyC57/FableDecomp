// std::vector<CShopItemDef>::_M_allocate_and_copy(size_type, const CShopItemDef*, const CShopItemDef*) -- STLport 4.6 _vector.h: room for n elements, then a copy of the range
// Leaf: ??$_M_allocate_and_copy@PBVCShopItemDef@@@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEPAVCShopItemDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9C63, 71 bytes, thiscall, `ret 0Ch`, compiled for size; one call, in operator= 0x004E9AD3.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: malloc 0x00BFEA0E, _Construct 0x004E9C39 for each element.
#define FABLE_RETAIL_DEF_CLASS_BASE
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
#include "engine/CShopItemDef.h"

template CShopItemDef* std::vector<CShopItemDef>::_M_allocate_and_copy(unsigned int, const CShopItemDef*, const CShopItemDef*);
