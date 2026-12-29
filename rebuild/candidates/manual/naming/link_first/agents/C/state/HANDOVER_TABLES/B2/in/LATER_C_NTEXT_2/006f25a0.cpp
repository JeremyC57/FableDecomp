// std::vector<CDefendingCombatantInfo::CProng*>::_M_insert_overflow(position, value, const __true_type&, fill_len, at_end) -- STLport 4.6: new storage for a vector of pointers
// Leaf: ?_M_insert_overflow@?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@IAEXPAPAVCProng@CDefendingCombatantInfo@@ABQAV34@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F25A0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
namespace std {
template void vector<CDefendingCombatantInfo::CProng*>::_M_insert_overflow(CDefendingCombatantInfo::CProng**, CDefendingCombatantInfo::CProng* const&, const __true_type&, unsigned int, bool);
}
