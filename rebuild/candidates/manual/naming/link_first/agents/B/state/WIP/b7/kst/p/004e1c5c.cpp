// std::__destroy_aux for std::pair<NHitLocations::CHitLocation, long> -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@VCHitLocation@NHitLocations@@J@std@@@std@@YIXPAU?$pair@VCHitLocation@NHitLocations@@J@0@0ABU__false_type@0@@Z
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NHitLocations_CHitLocation.h"
template void __fastcall std::__destroy_aux(std::pair<NHitLocations::CHitLocation, long>*, std::pair<NHitLocations::CHitLocation, long>*, const std::__false_type&);
