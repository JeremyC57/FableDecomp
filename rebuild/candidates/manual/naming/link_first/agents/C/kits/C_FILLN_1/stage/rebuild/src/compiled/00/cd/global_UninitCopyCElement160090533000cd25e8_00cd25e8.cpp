// std::__uninitialized_copy(CScriptGameResourceObjectScriptedThingBase*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_copy@PAVCScriptGameResourceObjectScriptedThingBase@@PAV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD25E8, oracle length 43 bytes.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template CScriptGameResourceObjectScriptedThingBase* __fastcall std::__uninitialized_copy(CScriptGameResourceObjectScriptedThingBase*, CScriptGameResourceObjectScriptedThingBase*, CScriptGameResourceObjectScriptedThingBase*, const std::__false_type&);
