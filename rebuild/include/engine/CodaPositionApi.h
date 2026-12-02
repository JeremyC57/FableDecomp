#ifndef FABLE_CODA_POSITION_API_H
#define FABLE_CODA_POSITION_API_H
#include "rebuild_abi.h"
#include "engine/CodaEnvironment.h"
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
#include "engine/CodaProcessingTypes.h"
#endif
#include "engine/CodaSourceTypes.h"
// GameCODA 2.10 public C API. The handle refers to an existing CODA source.
extern "C" void FABLE_STDCALL CODA_3DSourceSetPosition(CHANDLE source, const CVECTOR* position);
extern "C" void FABLE_STDCALL CODA_Commit();
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
extern "C" int FABLE_STDCALL CODA_SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation);
#endif
#endif
