// CODA_GetOutputConfig(COUTPUTCONFIG* config, int* speakerSeparation) -- GameCODA C API: read the output configuration; either pointer may be null
// Leaf: _CODA_GetOutputConfig@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33590, 47 bytes, __stdcall `ret 8`, equal to GameCODA SDK 2.10 CODAApi.lib ApiGlobal.obj.
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
#include "engine/CSalPlatform.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_GetOutputConfig(COUTPUTCONFIG* config, int* speakerSeparation)
{
    if (config)
        *config = CODA.GetSal().GetOutputConfig();
    if (speakerSeparation)
        *speakerSeparation = CODA.GetSal().GetSpeakerSeparation();
}
