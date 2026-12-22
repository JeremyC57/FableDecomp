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
#ifdef FABLE_RETAIL_CCODA3DSOURCE_SETTERS
// Opt-in (rows 0x00C34050 / 0x00C34180): guarded so that the other includers' compiler label numbers stay as landed.
extern "C" void FABLE_STDCALL CODA_3DSourceSetMaxDistance(CHANDLE source, float maxDistance);                        // 0x00C34050
extern "C" void FABLE_STDCALL CODA_3DSourceSetConeAngles(CHANDLE source, unsigned int inner, unsigned int outer);   // 0x00C34180
#endif
extern "C" void FABLE_STDCALL CODA_Commit();
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
extern "C" int FABLE_STDCALL CODA_SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation);
#endif
#endif
