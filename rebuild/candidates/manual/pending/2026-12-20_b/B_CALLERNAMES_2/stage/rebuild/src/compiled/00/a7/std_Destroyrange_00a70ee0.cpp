// std::__destroy_aux for std::pair<CCharString, C3DMeshVolume> -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@VCCharString@@VC3DMeshVolume@@@std@@@std@@YIXPAU?$pair@VCCharString@@VC3DMeshVolume@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00A70EE0, 96 bytes, `ret 4`: __fastcall (first ecx, last edx, the empty allocator by const
// Callees: ~CCharString @ 0x0099EAE0 (twice), operator delete @ 0x00BFE9BC (the count block).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DMeshVolume.h"
template void __fastcall std::__destroy_aux(std::pair<CCharString, C3DMeshVolume>*, std::pair<CCharString, C3DMeshVolume>*, const std::__false_type&);