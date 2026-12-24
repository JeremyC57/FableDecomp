// std::__destroy_aux(NScript::CQ_AmbushTradersScript::TeleportData*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__destroy_aux@PAUTeleportData@CQ_AmbushTradersScript@NScript@@@std@@YIXPAUTeleportData@CQ_AmbushTradersScript@NScript@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDC000, length 91 bytes.
// Callees: ~CCharString @ 0x0099EAE0, free @ 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_TELEPORTDATA_IMPLICIT_DTOR
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CQ_AmbushTradersScript.h"
template void __fastcall std::__destroy_aux(NScript::CQ_AmbushTradersScript::TeleportData*, NScript::CQ_AmbushTradersScript::TeleportData*, const std::__false_type&);
