// CODA_SetMacroFXFactor(float fFactor) -- the API entry for CCodaContext::SetMacroFxFactor
// Leaf: _CODA_SetMacroFXFactor@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33670, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_SetMacroFXFactor@4 (one source): the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and
//   ?SetMacroFxFactor@CCodaContext@@QAEXM@Z 0x00C3D3E0. Its caller is CAudioResources::CAudioResources 0x00C1C700, with 0.0f.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SetMacroFXFactor(float fFactor)
{
    CODA.SetMacroFxFactor(fFactor);
}
