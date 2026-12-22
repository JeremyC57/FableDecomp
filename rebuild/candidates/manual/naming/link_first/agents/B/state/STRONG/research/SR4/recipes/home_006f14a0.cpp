#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
// Leaf: ??$__uninitialized_copy@PBVCProng@CDefendingCombatantInfo@@PAV12@@std@@YIPAVCProng@CDefendingCombatantInfo@@PBV12@0PAV12@ABU__false_type@0@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng TProng;
template TProng* __fastcall std::__uninitialized_copy<const TProng*, TProng*>(const TProng*, const TProng*, TProng*, const std::__false_type&);
