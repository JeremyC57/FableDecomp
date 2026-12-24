// std::__uninitialized_fill_n(CScriptGameResourceObjectScriptedThingBase*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_fill_n@PAVCScriptGameResourceObjectScriptedThingBase@@IV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2613, oracle length 38 bytes.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template CScriptGameResourceObjectScriptedThingBase* __fastcall std::__uninitialized_fill_n(CScriptGameResourceObjectScriptedThingBase*, unsigned int, const CScriptGameResourceObjectScriptedThingBase&, const std::__false_type&);
