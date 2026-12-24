// std::__destroy_aux for CClassTypeInfo -- STLport 4.6
// Leaf: ??$__destroy_aux@PAVCClassTypeInfo@@@std@@YIXPAVCClassTypeInfo@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A37AF0, length 88 bytes (padded to 96).
// under a null test). The list holds a trivially destructible type (no per-node destructor). Nine callers
// Callees: CCharString::~CCharString @ 0x0099EAE0, free @ 0x00BFEA14 (nodes and sentinel).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CClassTypeInfo.h"
template void __fastcall std::__destroy_aux(CClassTypeInfo*, CClassTypeInfo*, const std::__false_type&);
