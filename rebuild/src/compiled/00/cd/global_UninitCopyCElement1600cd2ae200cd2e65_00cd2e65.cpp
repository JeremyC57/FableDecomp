// std::__uninitialized_copy(CScreenFilterSThingByPass*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_copy@PAUCScreenFilterSThingByPass@@PAU1@@std@@YIPAUCScreenFilterSThingByPass@@PAU1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2E65, oracle length 43 bytes.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
template CScreenFilterSThingByPass* __fastcall std::__uninitialized_copy(CScreenFilterSThingByPass*, CScreenFilterSThingByPass*, CScreenFilterSThingByPass*, const std::__false_type&);
