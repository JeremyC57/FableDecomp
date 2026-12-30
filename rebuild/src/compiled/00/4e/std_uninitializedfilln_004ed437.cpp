// std::uninitialized_fill_n(CShopItemDef* first, unsigned int n, const CShopItemDef& x) -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Flags: /Gr
// Leaf: ??$uninitialized_fill_n@PAVCShopItemDef@@IV1@@std@@YIPAVCShopItemDef@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ED437, 34 bytes, __fastcall (first ecx, n edx, &x on the stack), `ret 4`; size TU.
// Identity (proven): its caller is vector<CShopItemDef>::_M_fill_insert 0x004ED161.
// Callee: std::_Construct<CShopItemDef, CShopItemDef> 0x004E9C39, out of line, for each element.
// Form: as row 0x00469149 (the same template function), shared headers.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CShopItemDef.h"
template CShopItemDef* __fastcall std::uninitialized_fill_n<CShopItemDef*, unsigned int, CShopItemDef>(CShopItemDef*, unsigned int, const CShopItemDef&);
