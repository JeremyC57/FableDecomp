// std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594C10, 35 bytes, thiscall; size TU
// Identity: its only caller is _M_insert_overflow 0x00594D36 of this vector. Twin: ~vector 0x00594BE8. Form of the landed 0x005FA018.
// Callees: __destroy_aux<pair<long, CDefPointer<const CContextSensitiveItemDef> >*> 0x00594697, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
#pragma optimize("s", on)
template void std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >::_M_clear();
