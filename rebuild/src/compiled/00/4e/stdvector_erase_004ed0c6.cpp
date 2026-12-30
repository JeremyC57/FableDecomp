// std::vector<CShopItemDef>::erase(iterator, iterator) -- STLport 4.6 _vector.h: moves the tail over the range and destroys the surplus at the end
// Leaf: ?erase@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEPAVCShopItemDef@@PAV3@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ED0C6, 60 bytes, thiscall, `ret 8`, compiled for size with a frame pointer; its one caller is resize 0x004ED07D, reached from CPersistContext::TransferVectorOfSubComponents<CShopItemDef> 0x004ECF6E.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: __copy_ptrs 0x004ED102 and __destroy_aux 0x004DA5BD.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CShopItemDef.h"

template CShopItemDef* std::vector<CShopItemDef>::erase(CShopItemDef*, CShopItemDef*);
