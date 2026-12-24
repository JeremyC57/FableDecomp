// std::fill(CScriptGameResourceObjectScriptedThingBase*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$fill@PAVCScriptGameResourceObjectScriptedThingBase@@V1@@std@@YIXPAVCScriptGameResourceObjectScriptedThingBase@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2AFD.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template void __fastcall std::fill(CScriptGameResourceObjectScriptedThingBase*, CScriptGameResourceObjectScriptedThingBase*, const CScriptGameResourceObjectScriptedThingBase&);
