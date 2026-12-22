// std::vector<CQuickAccessItemButtonGuiDef>::_M_clear() -- destroy the elements, free the block (STLport 4.6 _vector.h, protected)
// Leaf: ?_M_clear@?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046EE0A.
// Identity: STLport 4.6 _vector.h _M_clear (destroy, then free): called from landed vector<CQuickAccessItemButtonGuiDef>::_M_insert_overflow and operator=; the destructor of the same vector is another body.
// Form of the landed 0x004773CE.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
#pragma optimize("s", on)
template void std::vector<CQuickAccessItemButtonGuiDef>::_M_clear();
