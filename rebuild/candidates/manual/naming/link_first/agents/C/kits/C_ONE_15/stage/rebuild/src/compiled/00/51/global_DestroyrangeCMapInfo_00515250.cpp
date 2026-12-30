// std::__destroy_aux for CMapInfo -- STLport 4.6
// Leaf: ??$__destroy_aux@PAVCMapInfo@@@std@@YIXPAVCMapInfo@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00515250, length 101 bytes (padded to 112).
// Callees: CCharString::~CCharString @ 0x0099EAE0, operator delete @ 0x00BFE9BC (count block).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMapInfo.h"
template void __fastcall std::__destroy_aux<CMapInfo*>(CMapInfo*, CMapInfo*, const std::__false_type&);
