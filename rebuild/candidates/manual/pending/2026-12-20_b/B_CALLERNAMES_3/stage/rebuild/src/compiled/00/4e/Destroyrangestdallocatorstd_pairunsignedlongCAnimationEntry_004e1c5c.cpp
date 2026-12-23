// std::__destroy_aux for std::pair<NHitLocations::CHitLocation, long> -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@VCHitLocation@NHitLocations@@J@std@@@std@@YIXPAU?$pair@VCHitLocation@NHitLocations@@J@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1C5C, 27 bytes, size code. Callee: NHitLocations::CHitLocation::~CHitLocation 0x00710900.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#include "fable_string.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NHitLocations_CHitLocation.h"
template void __fastcall std::__destroy_aux<std::pair<NHitLocations::CHitLocation, long>*>(std::pair<NHitLocations::CHitLocation, long>*, std::pair<NHitLocations::CHitLocation, long>*, const std::__false_type&);
