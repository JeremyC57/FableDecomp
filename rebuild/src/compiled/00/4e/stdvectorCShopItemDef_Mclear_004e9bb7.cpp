// std::vector<CShopItemDef>::_M_clear() -- STLport: destroy [_M_start, _M_finish) and free the block
// Leaf: ?_M_clear@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9BB7, 35 bytes, plain `ret` (__thiscall).
// Identity: the element is CShopItemDef: the element copy-constructor 0x004E9C39 stores vtable 0x0123B644, whose RTTI locator is `.?AVCShopItemDef@@`; the retail element stride is 0x48
// Form: as row 0x00CD325F (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CShopItemDef.h"
#pragma optimize("s", on)
template void std::vector<CShopItemDef>::_M_clear();
