// std::__uninitialized_fill_n(CScreenFilterSThingByPass*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_fill_n@PAUCScreenFilterSThingByPass@@IU1@@std@@YIPAUCScreenFilterSThingByPass@@PAU1@IABU1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2E90, oracle length 38 bytes.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
template CScreenFilterSThingByPass* __fastcall std::__uninitialized_fill_n(CScreenFilterSThingByPass*, unsigned int, const CScreenFilterSThingByPass&, const std::__false_type&);
