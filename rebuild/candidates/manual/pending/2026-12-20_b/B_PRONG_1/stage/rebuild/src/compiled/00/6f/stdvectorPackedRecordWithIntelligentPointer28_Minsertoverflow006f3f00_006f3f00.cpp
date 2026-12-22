// std::vector<CDefendingCombatantInfo::CProng>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCProng@CDefendingCombatantInfo@@V?$allocator@VCProng@CDefendingCombatantInfo@@@std@@@std@@IAEXPAVCProng@CDefendingCombatantInfo@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /Gr
// Layout: element stride28 derived from retail pointer division and allocation.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng CProng;
template void std::vector<CProng>::_M_insert_overflow(CProng*, const CProng&, const std::__false_type&, unsigned int, bool);
