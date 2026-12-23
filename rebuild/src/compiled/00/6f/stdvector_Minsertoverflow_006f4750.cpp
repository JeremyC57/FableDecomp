// std::vector<CDefendingCombatantInfo::CCombatRing>::_M_insert_overflow -- STLport 4.6
// Leaf: ?_M_insert_overflow@?$vector@VCCombatRing@CDefendingCombatantInfo@@V?$allocator@VCCombatRing@CDefendingCombatantInfo@@@std@@@std@@IAEXPAVCCombatRing@CDefendingCombatantInfo@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4750, 250 bytes, `ret 0x14`.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x006F40A0, __uninitialized_fill_n 0x006F40F0,
//   the high argument slot; the tag-taking callees are same-TU noinline stand-ins.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (opt-ins taken from the callees retail reaches).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
template void std::vector<CDefendingCombatantInfo::CCombatRing>::_M_insert_overflow(CDefendingCombatantInfo::CCombatRing*, const CDefendingCombatantInfo::CCombatRing&, const std::__false_type&, unsigned int, bool);
