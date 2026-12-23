// std::fill for CIDrawEnvironmentParams::CThemeChannel -- STLport 4.6
// Leaf: ??$fill@PAUCThemeChannel@CIDrawEnvironmentParams@@U12@@std@@YIXPAUCThemeChannel@CIDrawEnvironmentParams@@0ABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6560, 37 bytes (+ int3 padding), `ret 4`.
// Callees: CThemeChannel::operator= @ 0x006B6180 (landed; catalog "CBlendedEnvironmentTheme::operator=" is propagated).
//   (0x1F0) and the callee (the landed CThemeChannel::operator=) name the element.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN              // the elements' operator= 0x006B6180 calls the vector assignments
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIDrawEnvironment.h"
template void __fastcall std::fill(CIDrawEnvironmentParams::CThemeChannel*, CIDrawEnvironmentParams::CThemeChannel*, const CIDrawEnvironmentParams::CThemeChannel&);
