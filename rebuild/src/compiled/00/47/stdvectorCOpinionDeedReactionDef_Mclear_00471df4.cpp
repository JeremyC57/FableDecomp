// std::vector<COpinionDeedReactionDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCOpinionDeedReactionDef@@V?$allocator@VCOpinionDeedReactionDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471DF4, 35 bytes, thiscall; size TU
// Identity: called by operator= 0x00471CC5 and _M_insert_overflow 0x0047978D of this vector; COpinionDeedEffectsDef::operator= 0x00471A77 calls it for Reaction (Ego_r.pdb).
// Callees: __destroy_aux<COpinionDeedReactionDef*> 0x00450AEA, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)
template void std::vector<COpinionDeedReactionDef>::_M_clear();
