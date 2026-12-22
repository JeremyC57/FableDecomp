// std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594BE8, 35 bytes, thiscall; size TU
// Identity: its only caller is 0x00591B7F, which binds this spelling; FableWin.pdb has it. Twin: _M_clear 0x00594C10.
// Callees: __destroy_aux<pair<long, CDefPointer<const CContextSensitiveItemDef> >*> 0x00594697, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
#pragma optimize("s", on)
template std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >::~vector();
