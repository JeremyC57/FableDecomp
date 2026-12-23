// std::__destroy_aux for CDefendingCombatantInfo::CCombatRing -- STLport 4.6
// Leaf: ??$__destroy_aux@PAVCCombatRing@CDefendingCombatantInfo@@@std@@YIXPAVCCombatRing@CDefendingCombatantInfo@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F44E0, length 77 bytes.
// Callees: ~CBaseIntelligentPointer @ 0x00A01C10, free @ 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
template void __fastcall std::__destroy_aux(CDefendingCombatantInfo::CCombatRing*, CDefendingCombatantInfo::CCombatRing*, const std::__false_type&);
