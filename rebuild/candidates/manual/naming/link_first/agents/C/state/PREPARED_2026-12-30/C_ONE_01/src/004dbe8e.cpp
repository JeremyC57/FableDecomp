// std::__destroy_aux for std::pair<CCharString, CTCBase::CRegisteredTCInfo> -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@0ABU__false_type@0@@Z
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
template void __fastcall std::__destroy_aux(std::pair<CCharString, CTCBase::CRegisteredTCInfo>*, std::pair<CCharString, CTCBase::CRegisteredTCInfo>*, const std::__false_type&);
