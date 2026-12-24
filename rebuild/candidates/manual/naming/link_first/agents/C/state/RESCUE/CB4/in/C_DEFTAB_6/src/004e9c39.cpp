// _global::Construct_ShopItemDef_004e9c39(CShopItemDef*, const CShopItemDef&) -- STLport _Construct: placement copy-construct one CShopItemDef (CDefClassBase base, the item type, the 28-byte CShopItem)
// Leaf: ??$_Construct@VCShopItemDef@@V1@@std@@YIXPAVCShopItemDef@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E9C39, length 42 bytes.
// Callee: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C. Own vtable 0x0123B644 (RTTI: CShopItemDef).
// Shape: /Gr TU (__fastcall: destination in ecx, source in edx; esi/edi kept for the block move). `new (p) T(v)`
// null-tests the placement result, then the implicit copy constructor: the base copy constructor, the vtable store,
// Type (+0x28) and the POD CShopItem (+0x2C, 7 words) as one `rep movsd`. The count is loaded with `push 7 ; pop ecx`,
// the size-optimised idiom (#pragma optimize("s", on)). Under "s" the implicit copy constructor is emitted out of line
// (a bare `push edx ; call`), so the memberwise copy constructor is spelled out and __forceinline.
// Layout from engine/CShopItemDef.h (PDB: Type +0x28, Item_* +0x2C..+0x44, sizeof 0x48); modelled locally because the
// generated header is a flat byte-packed POD (no base class, no virtual), which cannot express the base copy
// constructor. CDefClassBase is 0x25 bytes byte-packed (landed 0x006250B0 model).
// Label correction: the catalog's `_Cons_val<allocator<pair<CCharString,pair<long,CDateAndTime>>>>` is propagated.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_CSHOPITEMDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CSHOPITEMDEF
#include "fable_compiler.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CShopItemDef.h"

inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val)
{
    new (__p) _T1(__val);
}
template void __fastcall _Construct<CShopItemDef, CShopItemDef>(CShopItemDef* __p, const CShopItemDef& __val);
}
