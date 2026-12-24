// std::uninitialized_fill_n(CScriptGameResourceObjectScriptedThingBase*, ..): the dispatch to __uninitialized_fill_n -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$uninitialized_fill_n@PAVCScriptGameResourceObjectScriptedThingBase@@IV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD26D7.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template CScriptGameResourceObjectScriptedThingBase* __fastcall std::uninitialized_fill_n(CScriptGameResourceObjectScriptedThingBase*, unsigned int, const CScriptGameResourceObjectScriptedThingBase&);
