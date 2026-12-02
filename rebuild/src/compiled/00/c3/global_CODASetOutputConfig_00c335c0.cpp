// Leaf: _CODA_SetOutputConfig@8
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" int FABLE_STDCALL CODA_SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation)
{
    return CODA.SetOutputConfig(config, speakerSeparation) ? 1 : 0;
}
