// Leaf: ??$__uninitialized_fill_n@PAVCProng@
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng CProng;
template CProng* std::__uninitialized_fill_n<CProng*,unsigned int,CProng>(CProng*, unsigned int, const CProng&, const std::__false_type&);
