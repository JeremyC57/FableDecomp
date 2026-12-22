// std::vector<std::pair<C3DVector, CCharString> >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006568CF, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x00656D5E of this vector (FableWin.pdb has the vector, player_gui.obj).
// Callees: __destroy_aux<pair<C3DVector, CCharString>*> 0x00440BD0, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#pragma optimize("s", on)
template void std::vector<std::pair<C3DVector, CCharString> >::_M_clear();
