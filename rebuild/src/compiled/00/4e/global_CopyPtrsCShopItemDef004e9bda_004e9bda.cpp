// std::__copy_ptrs(const CShopItemDef*, const CShopItemDef*, CShopItemDef*, const __false_type&) -- STLport 4.6 _algobase.h: assigns the range forwards, element by element
// Leaf: ??$__copy_ptrs@PBVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9BDA, 95 bytes, the range in ecx and edx, `ret 8`, compiled for size with a frame pointer; two calls, in operator= 0x004E9AD3.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: CDefClassBase::operator= 0x00431F10; Type and the seven words of Item follow it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CShopItemDef.h"

template CShopItemDef* FABLE_FASTCALL std::__copy_ptrs<const CShopItemDef*, CShopItemDef*>(const CShopItemDef*, const CShopItemDef*, CShopItemDef*, const std::__false_type&);
