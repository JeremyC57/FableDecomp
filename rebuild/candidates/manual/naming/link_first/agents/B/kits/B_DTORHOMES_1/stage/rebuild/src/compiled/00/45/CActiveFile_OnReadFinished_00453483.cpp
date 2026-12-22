// std::vector<COpinionDeedReactionDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCOpinionDeedReactionDef@@V?$allocator@VCOpinionDeedReactionDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453483, 35 bytes, thiscall; size TU
// Identity: its only caller is ~COpinionDeedEffectsDef 0x00456DC0 at +0x54; Ego_r.pdb member Reaction, vector<COpinionDeedReactionDef>.
// Callees: __destroy_aux<COpinionDeedReactionDef*> 0x00450AEA (__fastcall range destructor), free 0x00BFEA14. Form of the landed 0x004533E3.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)
template std::vector<COpinionDeedReactionDef>::~vector();
