// std::__copy_backward_ptrs<CShopItemDef*, CShopItemDef*>(first, last, result, const __false_type&) -- STLport __copy_backward_ptrs over the 0x48-byte shop item defs, last to first (the SGI __copy_backward inlined)
// Leaf: ??$__copy_backward_ptrs@PAVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ED2F1, length 98 bytes (size-optimised TU with frame pointers).
// Name: the STLport 4.6 form of this body on its real element type; the only caller is vector<CShopItemDef>::_M_fill_insert 0x004ED161 (no PDB name set lists the instance).
// Element: CShopItemDef, 0x48 bytes: the CDefClassBase part through its out-of-line operator= 0x00431F10, Type at +0x28, the 28-byte CShopItem at +0x2C.
#pragma optimize("s", on)   // above the headers: CShopItemDef::operator= is size code in the landed copies too
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CShopItemDef.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "stlport/fable_containers.h"
#pragma optimize("y", off)
template CShopItemDef* __fastcall std::__copy_backward_ptrs<CShopItemDef*, CShopItemDef*>(CShopItemDef*, CShopItemDef*, CShopItemDef*, const std::__false_type&);
