// std::vector<std::map<unsigned long, NUISystem::CUIState> >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@V?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CDA0, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x0053CEF6 of this vector, which binds this spelling. Was CActiveFile::OnReadFinished, a propagated label.
// Callees: __destroy_aux<map<unsigned long, CUIState>*> 0x0053CC6A, free 0x00BFEA14.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
template void std::vector<std::map<unsigned long, NUISystem::CUIState> >::_M_clear();
