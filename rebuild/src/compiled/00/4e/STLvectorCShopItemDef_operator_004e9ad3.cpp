// std::vector<CShopItemDef>::operator=(const vector&) -- STLport 4.6 _vector.c: assignment of the shop item definitions: a new block when the source outgrows the capacity, else assignment over the live elements and destruction or construction of the rest
// Leaf: ??4?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9AD3, 228 bytes, thiscall, `ret 4`, compiled for size with a frame pointer; two calls, at 0x004E9852 and 0x004E985E in CShopDef::operator= 0x004E9813 (DefaultStock, StockCategoryDefaults). The element has 0x48 bytes.
// Callees: _M_allocate_and_copy 0x004E9C63, _M_clear 0x004E9BB7, __copy_ptrs 0x004E9BDA, __destroy_aux 0x004DA5BD, _Construct 0x004E9C39.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CShopItemDef.h"

template std::vector<CShopItemDef>& std::vector<CShopItemDef>::operator=(const std::vector<CShopItemDef>&);
