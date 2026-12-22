// std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo> >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@V?$allocator@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1BFB, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x004E3526 of this vector (CTCBase's registry; FableWin.pdb has the vector).
// Callees: __destroy_aux<pair<CCharString, CTCBase::CRegisteredTCInfo>*> 0x004DBE8E, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
template void std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo> >::_M_clear();
