#ifndef FABLE_CODA_POSITION_API_H
#define FABLE_CODA_POSITION_API_H
#include "rebuild_abi.h"
#include "engine/CodaEnvironment.h"
#include "engine/CodaSourceTypes.h"
// GameCODA 2.10 public C API. The handle refers to an existing CODA source.
extern "C" void FABLE_STDCALL CODA_3DSourceSetPosition(CHANDLE source, const CVECTOR* position);
extern "C" void FABLE_STDCALL CODA_Commit();
#endif
